"""LLDB entry point for trace_function.sh (embedded Python, C++ debug info)."""
import linecache
import os
import re
from pathlib import Path

import lldb


def location(address):
    return address.GetFileAddress()


def install_breakpoints(target, name, compact=False):
    filename, separator, line = name.rpartition(":")
    if separator and filename and line.isdecimal():
        entries = target.BreakpointCreateByLocation(filename, int(line))
    else:
        entries = target.BreakpointCreateByName(name)
    if not entries.GetNumLocations():
        raise RuntimeError(f"No function named {name!r} in the compiled program. "
                           "For a method, try ClassName::method.")
    starts = set()
    entry_sites = set()
    sites = set()
    returns = {}
    for i in range(entries.GetNumLocations()):
        address = entries.GetLocationAtIndex(i).GetAddress()
        func = address.GetFunction()
        if not func.IsValid():
            continue
        starts.add(location(func.GetStartAddress()))
        entry_sites.add(location(address))
        if compact:
            exits = [i for i in func.GetInstructions(target)
                     if (i.GetMnemonic(target) or "").lower().startswith("ret")]
            if not exits:
                raise RuntimeError("No supported return instruction; use DFS_TRACE_VIEW=lines.")
            for instruction in exits:
                pc = location(instruction.GetAddress())
                returns[pc] = func.GetType().GetFunctionReturnType()
                sites.add(pc)
        unit = address.GetCompileUnit()
        for j in range(unit.GetNumLineEntries()):
            row = unit.GetLineEntryAtIndex(j)
            addr = row.GetStartAddress()
            if (row.GetLine() and addr.GetFunction() == func
                    and location(addr) >= location(address)):
                if compact:
                    text = linecache.getline(row.GetFileSpec().fullpath, row.GetLine())
                    if not re.search(r"\breturn\b", text.split("//")[0]):
                        continue
                sites.add(location(addr))
    if not starts:
        raise RuntimeError("The selected function has no source-level debug information.")
    for site in sorted(sites - entry_sites):
        addr = target.ResolveFileAddress(site)
        if not target.BreakpointCreateBySBAddress(addr).GetNumLocations():
            raise RuntimeError(f"Could not set a trace breakpoint at {site:#x}.")
    return starts, entry_sites, returns


def display(value):
    if not value.IsValid() or value.GetError().Fail():
        return "<unavailable>"
    if value.GetType().IsReferenceType():
        value = value.Dereference()
    summary = value.GetSummary()
    scalar = value.GetValue()
    if summary or scalar:
        return (summary or scalar)[:160]
    return "<" + (value.GetTypeName() or "object") + ">"


def node_description(frame):
    """Return a printable identity and whether this is an empty-node call."""
    nodes = []
    for arg in frame.GetVariables(True, False, False, True):
        typ = arg.GetType()
        if not typ.IsPointerType():
            continue
        pointee = typ.GetPointeeType()
        fields = {pointee.GetFieldAtIndex(i).GetName()
                  for i in range(pointee.GetNumberOfFields())}
        if not ({"left", "right"} <= fields or "children" in fields):
            continue
        empty = arg.GetValueAsUnsigned() == 0
        value = "null" if empty else "node"
        if not empty:
            for field in ("val", "value", "data", "key"):
                if field in fields:
                    value = display(arg.Dereference().GetChildMemberWithName(field))
                    break
        nodes.append((arg.GetName() or "node", value, empty))
    if len(nodes) == 1:
        _, value, empty = nodes[0]
        return ("null" if empty else "value=" + value), empty
    if nodes:
        return ", ".join(f"{name}={value}" for name, value, _ in nodes), all(
            empty for _, _, empty in nodes)
    for arg in frame.GetVariables(True, False, False, True):
        if arg.GetName() in ("u", "v", "node", "root", "currNode"):
            if arg.GetType().GetTypeFlags() & lldb.eTypeIsInteger:
                return f"{arg.GetName()}={display(arg)}", False
    return "", False


def child_branch(thread, target):
    caller = thread.GetFrameAtIndex(1)
    # The caller PC is the return address. Inspect the calling instruction.
    addr = target.ResolveLoadAddress(caller.GetPC() - 1)
    row = addr.GetLineEntry()
    if not row.IsValid():
        return "child"
    code = linecache.getline(row.GetFileSpec().fullpath, row.GetLine()).split("//")[0]
    # Restrict to the calling expression when multiple calls share a line.
    calls = list(re.finditer(r"\b\w+\s*\(([^()]*)\)", code))
    column = row.GetColumn() - 1
    match = next((m for m in calls if m.start() <= column < m.end()), None)
    if not match and len(calls) == 1:
        match = calls[0]
    if not match:
        return "child"
    sides = re.findall(r"(?:->|\.)\s*(left|right)\b", match[1])
    if len(sides) == 1:
        return sides[0] + " child"
    if sides:
        return "/".join(sides) + " children"
    return "child"


def exit_values(frame, target, watches):
    values = {}
    row = frame.GetLineEntry()
    for var in frame.GetVariables(False, True, False, True):
        name = var.GetName()
        decl = var.GetDeclaration()
        # A base-case return can precede locals that LLDB already exposes.
        if not name or not decl.IsValid() or decl.GetLine() >= row.GetLine():
            continue
        # Automatically summarize initialized scalar declarations only.
        declaration = linecache.getline(decl.GetFileSpec().fullpath, decl.GetLine())
        if not re.search(r"\b" + re.escape(name) + r"\s*(?:=|\{)", declaration):
            continue
        if var.GetType().GetTypeFlags() & (lldb.eTypeIsInteger | lldb.eTypeIsFloat):
            values[name] = display(var)
    for path in watches:
        var = frame.GetValueForVariablePath(path, lldb.eNoDynamicValues)
        if not var.IsValid():
            var = target.FindFirstGlobalVariable(path)
        if var.IsValid() and not var.GetType().IsPointerType():
            values[path] = display(var)
    return values


def integer_return(frame, target, typ):
    flags = typ.GetTypeFlags()
    width = typ.GetByteSize() * 8
    if not (flags & lldb.eTypeIsInteger and 0 < width <= 64):
        return ""
    arch = target.GetTriple().split("-")[0]
    register = {"arm64": "x0", "arm64e": "x0", "aarch64": "x0",
                "x86_64": "rax", "x86_64h": "rax"}.get(arch)
    if not register:
        return ""
    reg = frame.FindRegister(register)
    if not reg.IsValid() or reg.GetError().Fail():
        return ""
    n = reg.GetValueAsUnsigned() & ((1 << width) - 1)
    if typ.GetCanonicalType().GetName() == "bool":
        return " true" if n else " false"
    if flags & lldb.eTypeIsSigned and n >= 1 << (width - 1):
        n -= 1 << width
    return " " + str(n)


def compact_stop(thread, target, entries, returns, watches, stack):
    frame = thread.GetFrameAtIndex(0)
    pc = location(frame.GetPCAddress())
    if pc in entries:
        branch = child_branch(thread, target) if stack else "root"
        node, empty = node_description(frame)
        helper = os.environ.get("DFS_TRACE_LABEL") or os.environ.get("DFS_TRACE_FUNCTION", "dfs")
        if re.search(r":\d+$", helper):
            helper = "dfs"
        indent = "  " * len(stack)
        label = f"{branch}: {helper}({node})"
        stack.append({"label": label, "indent": indent, "empty": empty, "values": {}})
        if not empty:
            print(f"{indent}CALL {label}", flush=True)
    if not stack:
        raise RuntimeError("Trace lost the call entry; select the first executable line.")
    call = stack[-1]
    if pc in returns:
        result = integer_return(frame, target, returns[pc])
        label, indent = call["label"], call["indent"]
        if call["empty"]:
            print(f"{indent}CALL {label} -> return{result}", flush=True)
        else:
            values = "  ".join(f"{k}={v}" for k, v in call["values"].items())
            suffix = "   " + values if values else ""
            arrow = " ->" if result else ""
            print(f"{indent}RETURN {label}{arrow}{result}{suffix}", flush=True)
        stack.pop()
    elif not call["empty"]:
        call["values"] = exit_values(frame, target, watches)


def trace(target, name, watches, directory):
    compact = os.environ.get("DFS_TRACE_VIEW") != "lines"
    starts, entries, returns = install_breakpoints(target, name, compact)
    stacks = {}
    launch = lldb.SBLaunchInfo([])
    launch.SetWorkingDirectory(os.getcwd())
    launch.AddOpenFileAction(0, os.environ["DFS_TRACE_INPUT"], True, False)
    for fd, filename in [(1, "stdout"), (2, "stderr")]:
        launch.AddOpenFileAction(fd, str(directory / filename), False, True)
    error = lldb.SBError()
    process = target.Launch(launch, error)
    if error.Fail():
        raise RuntimeError("Cannot start the debugger: " + error.GetCString())

    records = {}
    step = calls = 0
    while process.GetState() == lldb.eStateStopped:
        thread = process.GetSelectedThread()
        if thread.GetStopReason() != lldb.eStopReasonBreakpoint:
            raise RuntimeError(thread.GetStopDescription(300) or "Program stopped unexpectedly")
        if compact:
            compact_stop(thread, target, entries, returns, watches,
                         stacks.setdefault(thread.GetThreadID(), []))
            step += 1
        else:
            frame = thread.GetFrameAtIndex(0)
            chain = [f.GetCFA() for f in thread.frames
                     if location(f.GetFunction().GetStartAddress()) in starts]
            if not chain:
                raise RuntimeError("Stopped outside the selected function.")
            depth = len(chain) - 1
            key = (thread.GetThreadID(), chain[0])
            for old in list(records):
                if old[0] == key[0] and old[1] not in chain:
                    del records[old]
            site = location(frame.GetPCAddress())
            if key not in records or site in entries:
                calls += 1
                records[key] = (calls, {})
            number, previous = records[key]
            step += 1
            row = frame.GetLineEntry()
            file = row.GetFileSpec().fullpath
            line = row.GetLine()
            code = linecache.getline(file, line).strip()
            indent = "  " * depth
            print(f"{step:04} {indent}#{number} {name}  {Path(file).name}:{line}  {code}", flush=True)
            values = {}
            for variable in frame.GetVariables(True, True, False, True):
                label = variable.GetName()
                if label:
                    values[label] = display(variable)
            for path in watches:
                variable = frame.GetValueForVariablePath(path, lldb.eNoDynamicValues)
                if not variable.IsValid():
                    variable = target.FindFirstGlobalVariable(path)
                values["watch " + path] = display(variable)
            for label, value in values.items():
                if previous.get(label) != value:
                    change = previous[label] + " -> " if label in previous else ""
                    print(f"       {indent}{label} = {change}{value}")
            previous.clear()
            previous.update(values)
        err = process.Continue()
        if err.Fail():
            raise RuntimeError(err.GetCString())
    if process.GetState() != lldb.eStateExited or process.GetExitStatus() < 0:
        raise RuntimeError(process.GetExitDescription() or "Debugger launch or execution failed")
    if not step:
        print("No calls reached. Check that your input exercises this function.")
    return process.GetExitStatus()


def run(debugger):
    debugger.SetAsync(False)
    directory = Path(os.environ["DFS_TRACE_DIR"])
    watches = list(filter(None, (directory / "watches").read_text().splitlines()))
    status = 1
    try:
        status = trace(debugger.GetSelectedTarget(), os.environ["DFS_TRACE_FUNCTION"],
                       watches, directory)
    except RuntimeError as error:
        print("Trace stopped:", error, flush=True)
    (directory / "status").write_text(str(status))

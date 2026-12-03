# Run a tree problem by number

From the repository root, run `./dfs 687`. When prompted, type `5 4 5 1 1 -1 5` or `[5,4,5,1,1,null,5]`. The shortcut supplies the length, compiles your source and traces its recursive helper. Bare `./dfs` still opens 687.

Use `./dfs 543` for another number, or pass a filename fragment or explicit path. If several files match, the shortcut lists their paths. For common level-order drivers it requests one line per tree. For other inputs, including parent arrays or queries, use the solution's normal input format. Use `./dfs 2246 --raw < input.txt` to feed an input file directly.

The shortcut recognizes ordinary recursive functions and recursive lambdas. When multiple approaches exist it prefers the first recognized approach called by the driver. To choose another, use `--function 'Class::method'` or `--function 'filename.cpp:LINE'` with the helper's first executable line. The source must compile as a standalone C++17 program and call the chosen helper.

# Debug a function in your existing tree solution

## Automatic trace (no edits to your C++ file)

Start in the folder containing your solution. Set this Terminal variable once:

```sh
tracer="/Users/dynamicsarvan/CP_DSA/Competitive-Programming-with-Sarvan_Yaduvanshi/19_Code_Debugging_And_Dry_Run_Tools/trace_function.sh"
```

For a standalone file named `solution.cpp` whose recursive method is `Solution::height`, run:

```sh
bash "$tracer" solution.cpp 'Solution::height'
```

Use the actual filename and function name. A free function named `calculate` needs just `calculate`. A method defined by several overloads can match more than one implementation. Select the recursive helper by name if you want its individual steps.

To include a shared answer, a node field, and test input:

```sh
bash "$tracer" solution.cpp 'Solution::height' 'this->ans' 'root->val' < input.txt
```

Use `ans` for a global and `this->ans` for a member. Optional watches are debugger variable paths such as `root->val` or `values[0]`. The runner builds a temporary C++17 debug executable and starts LLDB. The file must build on its own and its main function must call the selected logic. For a judge-only Solution class, point the runner at your local test driver that includes it. Use a small input first. For interactive stdin, enter the expected values; the program's own stdout and stderr are replayed after it finishes.

The default view prints the call tree: ROOT, LEFT and RIGHT, one line for a null return, and the initialized scalar locals observed at a return statement. Extra watches such as ans appear on the return summary. Actual integer return values are read on macOS Intel and Apple Silicon. CHILD is used when a call site does not uniquely identify a side. For a recursive lambda, select its first executable line as Filename.cpp:101. For the original line-by-line view, prefix the command with DFS_TRACE_VIEW=lines.

Requires a working C++17 compiler and LLDB with Python support and permission to launch a local process. Temporary build files are removed after the run.

## Manual header tracer (explicit observation points)


Open Terminal in this folder and run:

```sh
c++ -std=c++17 dfs_example.cpp -o /tmp/sarvan_dfs_demo
/tmp/sarvan_dfs_demo
```

The example uses the repository's binary-tree node and finds a longest path of equal values. Length counts edges. The final answer is `Longest same-value path: 2 edges`.

## Read one return

The first number is the event number. The number after # identifies one function call, even when several nodes have value 4. Each vertical bar adds one level of recursion. Find call #2, the left child of the root. Both its children have value 4. Each returns zero edges from its own leaf. Call #2 extends each matching arm by one edge.

```text
55  |  #2 LOCAL  through = 2 (first observation)
56  |  #2 SHARED  best: 0 -> 2
57  |  #2 RETURN  1
58  #1 RESUME  after call #2
```

The path through #2 uses both arms and scores 2. Its parent can extend only one arm, so #2 returns 1. The shared answer survives the return. A later call that also has a local named left gets its own history.

## Add it to your DFS

1. Include `dfs_debugging.h`. If your source is in another folder, use the relative path to the header or add this debugging folder to your compiler's include path.
2. Create one `dfs_debug::Trace trace;` before starting DFS. Pass it by reference to every recursive call.
3. At the top of DFS create `auto frame = trace.call(branch, nodeDescription);`. Use a branch name such as "root", "left", "right", or "child". For an adjacency list, use `std::to_string(u)` as the description. Keep the frame alive until the function returns.
4. Record the initial value and then record it again after each assignment you want to study. C++ needs these observation points to display your variables. Values can be numbers, strings, or anything printable with the stream insertion operator. For a vector, for example, you can record its size or a particular element.
5. Wrap each return, including base cases, in `return frame.returning(value);`. For a void DFS, call `frame.returning();` just before returning. The frame's destructor prints RESUME for the caller.

| In your code | What appears in the trace |
|---|---|
| `frame.local("size", size);` | This call's first value or its change since the last observation |
| `frame.shared("ans", ans);` | The answer across all calls, including updates made by a child |
| `frame.note("Skipping the parent edge");` | A reason for a branch or decision |
| `return frame.returning(size);` | The value sent back to the caller |

A value passed by reference, such as best in the demo, is shared just like a global. Use a distinct display name for each shared variable. For backtracking, record shared state after both the update and its undo. Start with a small tree so you can follow each frame.

## Save a long trace

```sh
/tmp/sarvan_dfs_demo 2> dfs_trace.txt
less dfs_trace.txt
```

The answer appears in the terminal and the trace goes into the file. In less, type `/SHARED` to find a shared-state event, press `n` for the next match, and `q` to quit.

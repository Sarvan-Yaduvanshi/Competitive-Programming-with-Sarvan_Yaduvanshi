#ifndef SARVAN_DFS_DEBUGGING_H
#define SARVAN_DFS_DEBUGGING_H

#include <cstddef>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

// C++17, single-threaded recursive DFS. Keep the Trace alive for the whole walk.
namespace dfs_debug {

class Trace {
    using Values = std::map<std::string, std::string>;

    std::ostream& out_;
    std::size_t step_ = 0;
    std::size_t calls_ = 0;
    std::size_t depth_ = 0;
    std::size_t active_ = 0;
    Values shared_;

    template<class T>
    static std::string show(const T& value) {
        std::ostringstream text;
        text << std::boolalpha << value;
        return text.str();
    }

    void line(std::size_t id, std::size_t depth, const char* event,
              const std::string& description) {
        out_ << ++step_ << "  ";
        for (std::size_t i = 0; i < depth; ++i) out_ << "|  ";
        out_ << '#' << id << ' ' << event << "  " << description << '\n';
    }

    static std::string update(Values& values, const std::string& name,
                              const std::string& now) {
        auto [it, fresh] = values.emplace(name, now);
        if (fresh) return name + " = " + now + " (first observation)";
        if (it->second == now) return name + " = " + now + " (unchanged)";
        std::string change = name + ": " + it->second + " -> " + now;
        it->second = now;
        return change;
    }

public:
    explicit Trace(std::ostream& output = std::cerr) : out_(output) {}
    Trace(const Trace&) = delete;
    Trace& operator=(const Trace&) = delete;

    class Frame {
        friend class Trace;
        Trace& trace_;
        const std::size_t parent_, id_, depth_;
        Values locals_;

        Frame(Trace& trace, const std::string& branch, const std::string& node)
            : trace_(trace), parent_(trace.active_), id_(++trace.calls_),
              depth_(trace.depth_) {
            log("CALL", branch + " -> " + node);
            trace_.active_ = id_;
            ++trace_.depth_;
        }

        void log(const char* kind, const std::string& text) {
            trace_.line(id_, depth_, kind, text);
        }

    public:
        Frame(const Frame&) = delete;
        Frame& operator=(const Frame&) = delete;

        ~Frame() {
            --trace_.depth_;
            trace_.active_ = parent_;
            if (parent_) trace_.line(parent_, depth_ - 1, "RESUME",
                                     "after call #" + std::to_string(id_));
        }

        template<class T>
        void local(const std::string& name, const T& value) {
            log("LOCAL", update(locals_, name, show(value)));
        }

        template<class T>
        void shared(const std::string& name, const T& value) {
            log("SHARED", update(trace_.shared_, name, show(value)));
        }

        void note(const std::string& explanation) { log("STEP", explanation); }

        template<class T>
        T returning(T value) {
            log("RETURN", show(value));
            return value;
        }

        void returning() { log("RETURN", "void"); }
    };

    Frame call(const std::string& branch, const std::string& node) {
        return Frame(*this, branch, node);
    }
};

}  // namespace dfs_debug

#endif

#pragma once
#include <string>

namespace Common {

// Lightweight result type — no exceptions, just success/error message.
// Usage: Result r = ...; if (!r.ok) show(r.error);
struct Result {
    bool ok;
    std::string error;

    static Result success() { return {true, ""}; }
    static Result fail(const std::string& msg) { return {false, msg}; }
};

} // namespace Common

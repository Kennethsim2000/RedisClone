#pragma once

#include <string>
#include <vector>

namespace redis_clone
{

struct Command
{
    // Command name, such as "PING", "GET", or "SET".
    std::string name;

    // Arguments passed after the command name, in their original order.
    // For example, "SET key value" stores {"key", "value"} here.
    std::vector<std::string> arguments;
};

} // namespace redis_clone
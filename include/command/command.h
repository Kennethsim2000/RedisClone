#pragma once

#include <string>
#include <vector>

namespace redis_clone
{

struct Command
{
    std::string name;
    std::vector<std::string> arguments;
};

} // namespace redis_clone

#include "command/command_router.h"

#include <algorithm>
#include <cctype>
#include <utility>

namespace redis_clone
{
namespace
{

std::string normalize_name(std::string name)
{
    std::transform(name.begin(), name.end(), name.begin(),
                   [](unsigned char character) {
                       return static_cast<char>(std::toupper(character));
                   });
    return name;
}

} // namespace

void CommandRouter::register_handler(std::string name, Handler handler)
{
    handlers_.insert_or_assign(normalize_name(std::move(name)), std::move(handler));
}

Response CommandRouter::execute(const Command& command) const
{
    const auto it = handlers_.find(normalize_name(command.name));
    if (it == handlers_.end())
    {
        return Response::error("ERR unknown command '" + command.name + "'");
    }

    return it->second(command);
}

} // namespace redis_clone

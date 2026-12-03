#pragma once

#include "command/command.h"
#include "command/response.h"

#include <functional>
#include <string>
#include <unordered_map>

namespace redis_clone
{

class CommandRouter
{
public:
    using Handler = std::function<Response(const Command&)>;

    void register_handler(std::string name, Handler handler);

    [[nodiscard]] Response execute(const Command& command) const;

private:
    std::unordered_map<std::string, Handler> handlers_;
};

} // namespace redis_clone

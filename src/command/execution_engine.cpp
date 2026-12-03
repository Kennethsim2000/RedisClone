#include "command/execution_engine.h"

#include <cstdint>

namespace redis_clone
{
namespace
{

Response invalid_arguments(const std::string& command_name)
{
    return Response::error("ERR wrong number of arguments for '" + command_name + "' command");
}

} // namespace

ExecutionEngine::ExecutionEngine(Store& store)
    : store_(store)
{
    router_.register_handler("PING", [](const Command& command) {
        if (command.arguments.empty())
        {
            return Response::simple_string("PONG");
        }
        if (command.arguments.size() == 1)
        {
            return Response::bulk_string(command.arguments.front());
        }
        return invalid_arguments("ping");
    });

    router_.register_handler("ECHO", [](const Command& command) {
        if (command.arguments.size() != 1)
        {
            return invalid_arguments("echo");
        }
        return Response::bulk_string(command.arguments.front());
    });

    router_.register_handler("SET", [this](const Command& command) {
        if (command.arguments.size() != 2)
        {
            return invalid_arguments("set");
        }
        store_.set(command.arguments[0], command.arguments[1]);
        return Response::simple_string("OK");
    });

    router_.register_handler("GET", [this](const Command& command) {
        if (command.arguments.size() != 1)
        {
            return invalid_arguments("get");
        }

        const auto value = store_.get(command.arguments[0]);
        return value.has_value() ? Response::bulk_string(*value)
                                 : Response::null_bulk_string();
    });

    router_.register_handler("DEL", [this](const Command& command) {
        if (command.arguments.empty())
        {
            return invalid_arguments("del");
        }

        std::int64_t deleted = 0;
        for (const std::string& key : command.arguments)
        {
            if (store_.erase(key))
            {
                ++deleted;
            }
        }
        return Response::integer_value(deleted);
    });

    router_.register_handler("EXISTS", [this](const Command& command) {
        if (command.arguments.empty())
        {
            return invalid_arguments("exists");
        }

        std::int64_t count = 0;
        for (const std::string& key : command.arguments)
        {
            if (store_.contains(key))
            {
                ++count;
            }
        }
        return Response::integer_value(count);
    });
}

Response ExecutionEngine::execute(const Command& command) const
{
    return router_.execute(command);
}

} // namespace redis_clone

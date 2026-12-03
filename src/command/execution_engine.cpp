#include "command/execution_engine.h"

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
}

Response ExecutionEngine::execute(const Command& command) const
{
    return router_.execute(command);
}

} // namespace redis_clone

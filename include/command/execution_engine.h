#pragma once

#include "command/command_router.h"
#include "storage/store.h"

namespace redis_clone
{

class ExecutionEngine
{
public:
    explicit ExecutionEngine(Store& store);

    [[nodiscard]] Response execute(const Command& command) const;

private:
    Store& store_;
    CommandRouter router_;
};

} // namespace redis_clone

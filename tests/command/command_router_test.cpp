#include "command/command_router.h"

#include <gtest/gtest.h>

namespace redis_clone
{

TEST(CommandRouterTest, DispatchesRegisteredHandler)
{
    CommandRouter router;
    router.register_handler("PING", [](const Command&) {
        return Response::simple_string("PONG");
    });

    const Response response = router.execute({"PING", {}});

    EXPECT_EQ(response.type, ResponseType::SimpleString);
    EXPECT_EQ(response.text, "PONG");
}

TEST(CommandRouterTest, CommandNamesAreCaseInsensitive)
{
    CommandRouter router;
    router.register_handler("PING", [](const Command&) {
        return Response::simple_string("PONG");
    });

    const Response response = router.execute({"ping", {}});

    EXPECT_EQ(response.type, ResponseType::SimpleString);
    EXPECT_EQ(response.text, "PONG");
}

TEST(CommandRouterTest, UnknownCommandReturnsError)
{
    const CommandRouter router;

    const Response response = router.execute({"NOPE", {}});

    EXPECT_EQ(response.type, ResponseType::Error);
    EXPECT_NE(response.text.find("unknown command"), std::string::npos);
}

TEST(CommandRouterTest, RegisteringSameNameReplacesHandler)
{
    CommandRouter router;
    router.register_handler("PING", [](const Command&) {
        return Response::simple_string("OLD");
    });
    router.register_handler("ping", [](const Command&) {
        return Response::simple_string("NEW");
    });

    const Response response = router.execute({"PING", {}});

    EXPECT_EQ(response.text, "NEW");
}

} // namespace redis_clone

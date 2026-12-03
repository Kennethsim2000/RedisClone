#include "command/execution_engine.h"

#include <gtest/gtest.h>

namespace redis_clone
{

class ExecutionEngineTest : public ::testing::Test
{
protected:
    Store store;
    ExecutionEngine engine{store};
};

TEST_F(ExecutionEngineTest, PingReturnsPong)
{
    const Response response = engine.execute({"PING", {}});
    EXPECT_EQ(response.type, ResponseType::SimpleString);
    EXPECT_EQ(response.text, "PONG");
}

TEST_F(ExecutionEngineTest, PingWithMessageReturnsBulkString)
{
    const Response response = engine.execute({"PING", {"hello"}});
    EXPECT_EQ(response.type, ResponseType::BulkString);
    EXPECT_EQ(response.text, "hello");
}

TEST_F(ExecutionEngineTest, EchoReturnsItsArgument)
{
    const Response response = engine.execute({"ECHO", {"hello world"}});
    EXPECT_EQ(response.type, ResponseType::BulkString);
    EXPECT_EQ(response.text, "hello world");
}

TEST_F(ExecutionEngineTest, PingRejectsTooManyArguments)
{
    const Response response = engine.execute({"PING", {"one", "two"}});
    EXPECT_EQ(response.type, ResponseType::Error);
}

TEST_F(ExecutionEngineTest, EchoRejectsWrongArgumentCount)
{
    const Response response = engine.execute({"ECHO", {}});
    EXPECT_EQ(response.type, ResponseType::Error);
}

TEST_F(ExecutionEngineTest, SetAndGetShareStoreState)
{
    const Response set_response = engine.execute({"SET", {"user:1", "Kenneth"}});
    EXPECT_EQ(set_response.type, ResponseType::SimpleString);
    EXPECT_EQ(set_response.text, "OK");

    const Response get_response = engine.execute({"GET", {"user:1"}});
    EXPECT_EQ(get_response.type, ResponseType::BulkString);
    EXPECT_EQ(get_response.text, "Kenneth");
}

TEST_F(ExecutionEngineTest, GetMissingKeyReturnsNullBulkString)
{
    const Response response = engine.execute({"GET", {"missing"}});
    EXPECT_EQ(response.type, ResponseType::NullBulkString);
}

TEST_F(ExecutionEngineTest, SetOverwritesExistingValue)
{
    engine.execute({"SET", {"key", "first"}});
    engine.execute({"SET", {"key", "second"}});

    const Response response = engine.execute({"GET", {"key"}});
    ASSERT_EQ(response.type, ResponseType::BulkString);
    EXPECT_EQ(response.text, "second");
}

} // namespace redis_clone

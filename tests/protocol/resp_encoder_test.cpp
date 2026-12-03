#include "protocol/resp_encoder.h"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

namespace redis_clone
{

TEST(RespEncoderTest, EncodesSimpleString)
{
    EXPECT_EQ(encode_simple_string("OK"), "+OK\r\n");
}

TEST(RespEncoderTest, EncodesEmptySimpleString)
{
    EXPECT_EQ(encode_simple_string(""), "+\r\n");
}

TEST(RespEncoderTest, RejectsCarriageReturn)
{
    EXPECT_THROW(encode_simple_string("hello\rworld"), std::invalid_argument);
}

TEST(RespEncoderTest, RejectsLineFeed)
{
    EXPECT_THROW(encode_simple_string("hello\nworld"), std::invalid_argument);
}

} // namespace redis_clone

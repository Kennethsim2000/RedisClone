#pragma once

#include <cstdint>
#include <string>
#include <utility>

namespace redis_clone
{

enum class ResponseType
{
    SimpleString,
    Error,
    Integer,
    BulkString,
    NullBulkString
};

struct Response
{
    ResponseType type{ResponseType::NullBulkString};
    std::string text;
    std::int64_t integer{0};

    static Response simple_string(std::string value)
    {
        return {ResponseType::SimpleString, std::move(value), 0};
    }

    static Response error(std::string message)
    {
        return {ResponseType::Error, std::move(message), 0};
    }

    static Response integer_value(std::int64_t value)
    {
        return {ResponseType::Integer, {}, value};
    }

    static Response bulk_string(std::string value)
    {
        return {ResponseType::BulkString, std::move(value), 0};
    }

    static Response null_bulk_string()
    {
        return {ResponseType::NullBulkString, {}, 0};
    }
};

} // namespace redis_clone

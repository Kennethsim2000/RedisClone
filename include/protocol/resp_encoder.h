#pragma once

#include <string>

namespace redis_clone
{

// Encode a RESP2 simple string, including its type marker and CRLF terminator.
// Simple strings cannot contain carriage-return or line-feed characters.
[[nodiscard]] std::string encode_simple_string(const std::string& value);

} // namespace redis_clone

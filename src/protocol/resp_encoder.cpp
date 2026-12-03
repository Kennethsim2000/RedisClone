#include "protocol/resp_encoder.h"

#include <stdexcept>

namespace redis_clone
{

std::string encode_simple_string(const std::string& value)
{
    if (value.find_first_of("\r\n") != std::string::npos)
    {
        throw std::invalid_argument("RESP simple strings cannot contain CR or LF");
    }

    return "+" + value + "\r\n";
}

} // namespace redis_clone

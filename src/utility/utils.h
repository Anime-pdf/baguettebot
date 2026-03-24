#pragma once

#include <string>

#include <dpp/coro/task.h>

namespace dpp {
    class snowflake;
    class cluster;
}

inline std::string rtrim(std::string s);
inline std::string ltrim(std::string s);
inline std::string trim(std::string s);

void ReplaceAll(std::string& Str, const std::string& From, const std::string& To);

std::string current_date_time();

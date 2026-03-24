#include "command_dispatcher.h"

#include <functional>
#include <utility>

#include <dpp/cluster.h>

#include "logger/logger.h"

CCommandDispatcher::CommandCallback CCommandDispatcher::ms_NotFoundCallback = NotFoundCallback;
std::shared_ptr<dpp::cluster> CCommandDispatcher::ms_pCluster = nullptr;
std::map<std::string, CCommandDispatcher::CommandCallback> CCommandDispatcher::ms_CallbackMap = {
};

void CCommandDispatcher::SetNotFoundCallback(CCommandDispatcher::CommandCallback Callback) {
    ms_NotFoundCallback = std::move(Callback);
}

bool HasRole(const dpp::guild_member &member, const dpp::snowflake role_id) {
    return std::ranges::find(member.get_roles(), role_id) != member.get_roles().end();
}

dpp::task<> CCommandDispatcher::DispatchCommand(const dpp::slashcommand_t &event) {
    if (const auto it = ms_CallbackMap.find(event.command.get_command_name()); it != ms_CallbackMap.end()) {
        co_await it->second(event);
        co_return;
    }

    if (ms_NotFoundCallback) {
        co_await ms_NotFoundCallback(event);
    }
}

std::string ReplaceAll(std::string str, const std::string &from, const std::string &to) {
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
    return str;
}

dpp::task<> CCommandDispatcher::NotFoundCallback(const dpp::slashcommand_t &event) {
    co_await event.co_reply("Command not found! Command list will be updated soon, hopefully");
}

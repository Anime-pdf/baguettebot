#pragma once

#include <dpp/dispatcher.h>

class CCommandDispatcher final {
    typedef std::function<dpp::task<>(dpp::slashcommand_t)> CommandCallback;

    static std::map<std::string, CommandCallback> ms_CallbackMap;
    static CommandCallback ms_NotFoundCallback;
    static std::shared_ptr<dpp::cluster> ms_pCluster;

    static dpp::task<> NotFoundCallback(const dpp::slashcommand_t& event);

public:
    static void SetCluster(const std::shared_ptr<dpp::cluster> &pCluster) {
        ms_pCluster = pCluster;
    }
    static std::weak_ptr<dpp::cluster> Cluster() {
        return ms_pCluster;
    }

    static void SetNotFoundCallback(CommandCallback Callback);

    static dpp::task<> DispatchCommand(const dpp::slashcommand_t& event);
};

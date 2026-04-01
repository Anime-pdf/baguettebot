#include <command_dispatcher.h>
#include <dpp/dpp.h>
#include <logger/adapter.h>

int main() {
    std::string Token;
    dpp::snowflake GuildId;
    dpp::snowflake ChannelId;
    dpp::snowflake RoleId;
    std::string Message;

    try {
        using namespace nlohmann;

        std::ifstream ConfigFile("config.json");
        json Config = json::parse(ConfigFile);

        Token = Config["Token"].get<std::string>();
        GuildId = dpp::snowflake(Config["GuildId"].get<std::string>());
        ChannelId = dpp::snowflake(Config["ChannelId"].get<std::string>());
        RoleId = dpp::snowflake(Config["RoleId"].get<std::string>());
        Message = Config["Message"].get<std::string>();
    } catch (...) {
        g_Logger.Log(LogLevel::Critical, "Error getting config vars");
        return 1;
    }

    std::shared_ptr<dpp::cluster> Bot = std::make_shared<dpp::cluster>(Token, dpp::i_all_intents);
    CCommandDispatcher::SetCluster(Bot);

    std::map<dpp::snowflake, std::vector<dpp::snowflake>> MemberCache;

    g_Logger.SetLogLevel(LogLevel::Debug);

    Bot->on_log(DppLogAdapter::Logger());
    Bot->on_slashcommand(CCommandDispatcher::DispatchCommand);

    Bot->on_ready([&Bot](const dpp::ready_t &event) {
        g_Logger.Log<LogLevel::Info>("Started as {}. Guilds: {}", Bot->me.format_username(), event.guild_count);
    });

    Bot->on_guild_create([&GuildId, &MemberCache, &Bot](const dpp::guild_create_t &event) {
        if (event.created.id != GuildId)
            return;

        for (const auto &Member: event.created.members | std::views::values) {
            MemberCache.insert_or_assign(Member.user_id, Member.get_roles());
        }

        Bot->set_presence(dpp::presence(dpp::ps_online, dpp::at_watching, event.created.name));
    });

    Bot->on_guild_member_update(
            [&Bot, GuildId, &MemberCache, &RoleId, &ChannelId, &Message](const dpp::guild_member_update_t &event) {
                if (event.updating_guild.id != GuildId)
                    return;

                dpp::snowflake MemberId = event.updated.user_id;

                auto OldRoles = MemberCache.at(event.updated.user_id);
                auto NewRoles = event.updated.get_roles();

                if (MemberCache.contains(MemberId)) {
                    if (std::ranges::find(OldRoles, RoleId) == OldRoles.end() &&
                        std::ranges::find(NewRoles, RoleId) != NewRoles.end()) {
                        auto FormattedMessage = Message;
                        ReplaceAll(FormattedMessage, "{member}", event.updated.get_mention());
                        ReplaceAll(FormattedMessage, "{role}", dpp::utility::role_mention(RoleId));

                        Bot->message_create(dpp::message(ChannelId, FormattedMessage));
                    }
                }

                MemberCache.insert_or_assign(MemberId, NewRoles);
            });

    Bot->start(dpp::st_wait);

    return 0;
}

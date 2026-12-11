
#pragma once

#include <optional>
#include <string_view>

#include "mod/Config.h"

#include <pl/Mod.hpp>

namespace clange_me {

class ClangeMeMod {
public:
    static ClangeMeMod &instance();

    ClangeMeMod();

    [[nodiscard]] ll::mod::NativeMod &getSelf() const {
        return mSelf;
    }

    bool load();
    bool enable();
    bool disable();
    bool unload();

private:
    static void onModuleToggle(
        std::string_view moduleId,
        bool enabled
    );

    static void onConfigChanged(
        std::string_view moduleId,
        std::string_view key,
        std::string_view value
    );

    ll::mod::NativeMod &mSelf;
    ModConfig mConfig;
    std::optional<pl::config::ConfigFile<ModConfig>> mConfigFile;
};

} // namespace clange_me

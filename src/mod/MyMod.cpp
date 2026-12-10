
#include "mod/MyMod.h"

#include <filesystem>

#include <pl/Mod.hpp>

namespace clange_me {

ClangeMeMod &ClangeMeMod::instance() {
    static ClangeMeMod instance;
    return instance;
}

ClangeMeMod::ClangeMeMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool ClangeMeMod::load() {
    auto &self = getSelf();
    self.getLogger().debug("Loading SlaoqLeviShader...");

    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error(
            "Failed to create data directory {}: {}",
            self.getDataDir().string(), ec.message()
        );
        return false;
    }

    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error(
            "Failed to create config directory {}: {}",
            self.getConfigDir().string(), ec.message()
        );
        return false;
    }

    mConfigFile.emplace();

    if (!mConfigFile->load()) {
        self.getLogger().warn("Failed to load SlaoqLeviShader config");
        return false;
    }

    mConfig = mConfigFile->value();

    self.getLogger().info(
        "SlaoqLeviShader loaded. Enabled: {}",
        mConfig.enabled
    );

    return true;
}

bool ClangeMeMod::enable() {
    auto &self = getSelf();
    self.getLogger().debug("Enabling SlaoqLeviShader...");

    if (!mConfig.enabled) {
        self.getLogger().info("SlaoqLeviShader is disabled by config");
        return true;
    }

    self.getLogger().info("SlaoqLeviShader configuration activated");

    return true;
}

bool ClangeMeMod::disable() {
    getSelf().getLogger().debug("Disabling SlaoqLeviShader...");
    return true;
}

bool ClangeMeMod::unload() {
    getSelf().getLogger().debug("Unloading SlaoqLeviShader...");
    mConfigFile.reset();
    return true;
}

} // namespace clange_me

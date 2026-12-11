
#include "mod/MyMod.h"

#include <filesystem>
#include <string>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace clange_me {

namespace {

constexpr const char* MODULE_ID = "slaoq_levi_shader.graphics";

std::string boolValue(bool value) {
    return value ? "true" : "false";
}

void unregisterGraphicsModule() {
    pl::modmenu::unregisterModule(MODULE_ID);
}

}

ClangeMeMod &ClangeMeMod::instance() {
    static ClangeMeMod instance;
    return instance;
}

ClangeMeMod::ClangeMeMod()
    : mSelf(*ll::mod::NativeMod::current()) {}

bool ClangeMeMod::load() {
    auto &self = getSelf();

    self.getLogger().debug("Loading SlaoqLeviShader...");

    std::error_code ec;

    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) return false;

    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) return false;

    mConfigFile.emplace();

    if (!mConfigFile->load()) {
        self.getLogger().error("Failed to load config");
        mConfigFile.reset();
        return false;
    }

    mConfig = mConfigFile->value();

    self.getLogger().info("SlaoqLeviShader loaded");

    return true;
}

bool ClangeMeMod::enable() {
    auto &self = getSelf();

    self.getLogger().info("Registering SlaoqLeviShader menu...");

    auto builder = pl::modmenu::ModuleBuilder(
        MODULE_ID,
        "SlaoqLeviShader Graphics"
    );

    builder
        .modId(self.getId())
        .description("Graphics settings for SlaoqLeviShader")
        .defaultEnabled(mConfig.enabled)

        .config("dynamicShadows", "Dynamic Shadows",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.dynamicShadows))

        .config("realisticLighting", "Realistic Lighting",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.realisticLighting))

        .config("improvedWater", "Improved Water",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.improvedWater))

        .config("realisticFog", "Realistic Fog",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.realisticFog))

        .config("naturalColors", "Natural Colors",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.naturalColors))

        .config("reflections", "Reflections",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.reflections))

        .config("enhancedSky", "Enhanced Sky",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.enhancedSky))

        .config("bloom", "Bloom / Glow",
            pl::modmenu::ConfigType::Toggle,
            boolValue(mConfig.bloom))

        .config("bloomIntensity", "Bloom Intensity",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.bloomIntensity),
            "0", "200")

        .config("saturation", "Saturation",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.saturation),
            "0", "200")

        .config("brightness", "Brightness",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.brightness),
            "0", "200");

    const bool registered = builder.registerModule();

    if (!registered) {
        self.getLogger().error("Failed to register graphics menu");
        return false;
    }

    self.getLogger().info("SlaoqLeviShader menu registered!");

    return true;
}

bool ClangeMeMod::disable() {
    unregisterGraphicsModule();

    getSelf().getLogger().info("SlaoqLeviShader disabled");

    return true;
}

bool ClangeMeMod::unload() {
    unregisterGraphicsModule();

    getSelf().getLogger().info("SlaoqLeviShader unloaded");

    mConfigFile.reset();

    return true;
}

} // namespace clange_me

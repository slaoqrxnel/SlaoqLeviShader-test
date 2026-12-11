
#include "mod/MyMod.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <string>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace clange_me {

namespace {

constexpr const char* MODULE_ID = "slaoq_levi_shader.graphics";

bool parseBool(const std::string& value, bool fallback) {
    if (value == "true" || value == "1") return true;
    if (value == "false" || value == "0") return false;
    return fallback;
}

int parseInt(const std::string& value, int fallback) {
    char* end = nullptr;
    long result = std::strtol(value.c_str(), &end, 10);

    if (end == value.c_str() || *end != '\0')
        return fallback;

    return static_cast<int>(std::clamp(result, 0L, 10000L));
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
    auto& self = getSelf();

    self.getLogger().info("Loading SlaoqLeviShader...");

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

    self.getLogger().info("SlaoqLeviShader config loaded");

    return true;
}

bool ClangeMeMod::enable() {
    auto& self = getSelf();

    self.getLogger().info("Registering graphics menu...");

    auto builder = pl::modmenu::ModuleBuilder(
        MODULE_ID,
        "SlaoqLeviShader"
    );

    builder
        .modId(self.getId())
        .description("Graphics settings for SlaoqLeviShader")
        .defaultEnabled(mConfig.enabled)
        .onToggle(onModuleToggle)

        .config("dynamicShadows", "Dynamic Shadows",
            pl::modmenu::ConfigType::Toggle,
            mConfig.dynamicShadows ? "true" : "false")

        .config("realisticLighting", "Realistic Lighting",
            pl::modmenu::ConfigType::Toggle,
            mConfig.realisticLighting ? "true" : "false")

        .config("improvedWater", "Improved Water",
            pl::modmenu::ConfigType::Toggle,
            mConfig.improvedWater ? "true" : "false")

        .config("realisticFog", "Realistic Fog",
            pl::modmenu::ConfigType::Toggle,
            mConfig.realisticFog ? "true" : "false")

        .config("naturalColors", "Natural Colors",
            pl::modmenu::ConfigType::Toggle,
            mConfig.naturalColors ? "true" : "false")

        .config("reflections", "Reflections",
            pl::modmenu::ConfigType::Toggle,
            mConfig.reflections ? "true" : "false")

        .config("enhancedSky", "Enhanced Sky",
            pl::modmenu::ConfigType::Toggle,
            mConfig.enhancedSky ? "true" : "false")

        .config("bloom", "Bloom / Glow",
            pl::modmenu::ConfigType::Toggle,
            mConfig.bloom ? "true" : "false")

        .config("bloomIntensity", "Bloom Intensity",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.bloomIntensity), "0", "200")

        .config("bloomThreshold", "Bloom Threshold",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.bloomThreshold), "0", "200")

        .config("saturation", "Saturation",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.saturation), "0", "200")

        .config("brightness", "Brightness",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.brightness), "0", "200")

        .config("fogDistance", "Fog Distance",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.fogDistance), "0", "200")

        .config("waterIntensity", "Water Intensity",
            pl::modmenu::ConfigType::SliderInt,
            std::to_string(mConfig.waterIntensity), "0", "200")

        .onConfigChanged(onConfigChanged);

    if (!builder.registerModule()) {
        self.getLogger().error("Failed to register graphics menu");
        return false;
    }

    self.getLogger().info("SlaoqLeviShader menu registered!");

    return true;
}

void ClangeMeMod::onModuleToggle(
    std::string_view moduleId,
    bool enabled
) {
    if (moduleId != MODULE_ID) return;

    auto& mod = instance();

    if (!mod.mConfigFile) return;

    auto& config = mod.mConfigFile->value();

    config.enabled = enabled;
    mod.mConfig = config;

    if (!mod.mConfigFile->save()) {
        mod.getSelf().getLogger().warn("Failed to save module state");
    }
}

void ClangeMeMod::onConfigChanged(
    std::string_view moduleId,
    std::string_view key,
    std::string_view value
) {
    if (moduleId != MODULE_ID) return;

    auto& mod = instance();

    if (!mod.mConfigFile) return;

    auto& config = mod.mConfigFile->value();
    std::string val(value);

    if (key == "dynamicShadows")
        config.dynamicShadows = parseBool(val, config.dynamicShadows);
    else if (key == "realisticLighting")
        config.realisticLighting = parseBool(val, config.realisticLighting);
    else if (key == "improvedWater")
        config.improvedWater = parseBool(val, config.improvedWater);
    else if (key == "realisticFog")
        config.realisticFog = parseBool(val, config.realisticFog);
    else if (key == "naturalColors")
        config.naturalColors = parseBool(val, config.naturalColors);
    else if (key == "reflections")
        config.reflections = parseBool(val, config.reflections);
    else if (key == "enhancedSky")
        config.enhancedSky = parseBool(val, config.enhancedSky);
    else if (key == "bloom")
        config.bloom = parseBool(val, config.bloom);
    else if (key == "bloomIntensity")
        config.bloomIntensity = std::clamp(parseInt(val, config.bloomIntensity), 0, 200);
    else if (key == "bloomThreshold")
        config.bloomThreshold = std::clamp(parseInt(val, config.bloomThreshold), 0, 200);
    else if (key == "saturation")
        config.saturation = std::clamp(parseInt(val, config.saturation), 0, 200);
    else if (key == "brightness")
        config.brightness = std::clamp(parseInt(val, config.brightness), 0, 200);
    else if (key == "fogDistance")
        config.fogDistance = std::clamp(parseInt(val, config.fogDistance), 0, 200);
    else if (key == "waterIntensity")
        config.waterIntensity = std::clamp(parseInt(val, config.waterIntensity), 0, 200);
    else
        return;

    mod.mConfig = config;

    if (!mod.mConfigFile->save()) {
        mod.getSelf().getLogger().warn("Failed to save graphics config");
    }
}

bool ClangeMeMod::disable() {
    unregisterGraphicsModule();
    getSelf().getLogger().info("SlaoqLeviShader disabled");
    return true;
}

bool ClangeMeMod::unload() {
    unregisterGraphicsModule();
    mConfigFile.reset();

    getSelf().getLogger().info("SlaoqLeviShader unloaded");

    return true;
}

} // namespace clange_me

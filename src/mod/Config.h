
#pragma once

#include <string>
#include <string_view>

#include <pl/Config.hpp>

namespace clange_me {

struct ModConfig {
    int version = 1;
    bool enabled = true;

    bool dynamicShadows = true;
    bool realisticLighting = true;
    bool improvedWater = true;
    bool realisticFog = true;
    bool naturalColors = true;
    bool reflections = true;
    bool enhancedSky = true;
    bool bloom = true;

    int bloomIntensity = 125;
    int bloomThreshold = 70;
    int saturation = 115;
    int brightness = 100;
    int fogDistance = 80;
    int waterIntensity = 100;
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();

} // namespace clange_me

template <> struct pl::config::Schema<clange_me::ModConfig> {
    static constexpr std::string_view title = "SlaoqLeviShader";
    static constexpr std::string_view description = "Graphics configuration";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version")
            return {.title = "Version", .readOnly = true};
        if (name == "enabled")
            return {.title = "Enable SlaoqLeviShader"};

        if (name == "dynamicShadows")
            return {.title = "Dynamic Shadows"};
        if (name == "realisticLighting")
            return {.title = "Realistic Lighting"};
        if (name == "improvedWater")
            return {.title = "Improved Water"};
        if (name == "realisticFog")
            return {.title = "Realistic Fog"};
        if (name == "naturalColors")
            return {.title = "Natural Colors"};
        if (name == "reflections")
            return {.title = "Reflections"};
        if (name == "enhancedSky")
            return {.title = "Enhanced Sky"};
        if (name == "bloom")
            return {.title = "Bloom / Glow"};

        if (name == "bloomIntensity")
            return {.title = "Bloom Intensity"};
        if (name == "bloomThreshold")
            return {.title = "Bloom Threshold"};
        if (name == "saturation")
            return {.title = "Saturation"};
        if (name == "brightness")
            return {.title = "Brightness"};
        if (name == "fogDistance")
            return {.title = "Fog Distance"};
        if (name == "waterIntensity")
            return {.title = "Water Intensity"};

        return {};
    }
};

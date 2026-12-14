// V7 subtitle appearance presets and option generation.
#include <string>
#include <vector>

#include "check.h"
#include "../../src/player/subtitle_style.h"

TEST(subtitle_style_defaults_and_presets) {
    const substyle::Style defaults = substyle::defaults();
    CHECK_EQ(defaults[substyle::Size], 2);
    CHECK_EQ(defaults[substyle::Color], 0);
    CHECK_EQ(defaults[substyle::Position], 0);
    CHECK_EQ(substyle::presetOf(defaults), 0);
    const substyle::Style boxed = substyle::preset(1);
    CHECK_EQ(boxed[substyle::BackgroundOpacity], 3);
    CHECK_EQ(boxed[substyle::Edge], 0);
    CHECK_EQ(substyle::presetOf(boxed), 1);
}

TEST(subtitle_style_clamps_values_and_builds_mpv_options) {
    substyle::Style style = substyle::defaults();
    style[substyle::Size] = 99;
    style[substyle::Color] = -1;
    style = substyle::clamp(style);
    CHECK_EQ(style[substyle::Size], substyle::count(substyle::Size) - 1);
    CHECK_EQ(style[substyle::Color], 0);
    const auto options = substyle::mpvOptions(style);
    CHECK(!options.empty());
    bool foundScale = false;
    for (const auto &option: options) {
        if (option.first == "sub-scale") foundScale = true;
    }
    CHECK(foundScale);
}

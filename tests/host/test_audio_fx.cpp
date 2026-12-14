// V7 audio filter plans: surround clipping guard and optional dialogue / night processing.
#include <string>

#include "check.h"
#include "../../src/player/audio_fx.h"

TEST(audio_fx_downmixes_surround_and_limits_peaks) {
    const audiofx::Plan plan = audiofx::plan(6, audiofx::Options());
    CHECK(plan.downmix);
    CHECK(plan.active());
    CHECK(plan.af.find("aresample=ocl=stereo") != std::string::npos);
    CHECK(plan.af.find("alimiter=limit=0.977") != std::string::npos);
}

TEST(audio_fx_optional_dialogue_and_night_modes) {
    audiofx::Options options;
    options.dialogue = true;
    options.night = true;
    const audiofx::Plan surround = audiofx::plan(6, options);
    CHECK(surround.af.find("clev=1.189207") != std::string::npos);
    CHECK(surround.af.find("acompressor=") != std::string::npos);
    const audiofx::Plan stereo = audiofx::plan(2, options);
    CHECK(stereo.af.find("stereotools=") != std::string::npos);
    CHECK(stereo.af.find("alimiter=") != std::string::npos);
}

// HLS variant facts and safe request-header validation.
#include <string>

#include "check.h"
#include "../../src/iptv/stream_facts.h"

TEST(stream_facts_parses_hls_variants_and_languages) {
    const std::string body =
        "#EXTM3U\n"
        "#EXT-X-MEDIA:TYPE=AUDIO,GROUP-ID=\"audio\",LANGUAGE=\"spa\",NAME=\"Español\"\n"
        "#EXT-X-MEDIA:TYPE=SUBTITLES,GROUP-ID=\"subs\",LANGUAGE=\"eng\",NAME=\"English\"\n"
        "#EXT-X-STREAM-INF:BANDWIDTH=1800000,AVERAGE-BANDWIDTH=1500000,RESOLUTION=1280x720,FRAME-RATE=25,CODECS=\"avc1.64001f,mp4a.40.2\",VIDEO-RANGE=SDR\n"
        "720.m3u8\n"
        "#EXT-X-STREAM-INF:BANDWIDTH=9000000,AVERAGE-BANDWIDTH=7500000,RESOLUTION=3840x2160,FRAME-RATE=50,CODECS=\"hvc1.2.4.L153.B0\",VIDEO-RANGE=PQ\n"
        "2160.m3u8\n";
    streamfacts::HlsMaster master;
    CHECK(streamfacts::parseHls(body, master));
    CHECK_EQ(master.variants.size(), (size_t) 2);
    CHECK_EQ(master.variants[0].height, 720);
    CHECK_EQ(master.variants[1].width, 3840);
    CHECK_EQ(master.audioLanguages.size(), (size_t) 1);
    CHECK_EQ(master.audioLanguages[0], std::string("spa"));
    CHECK_EQ(master.subtitleLanguages[0], std::string("eng"));
    CHECK(streamfacts::variantFit(master.variants[0]) > streamfacts::variantFit(master.variants[1]));
    CHECK_EQ(streamfacts::bestVariant(master, 0), 0);
}

TEST(stream_facts_rejects_unsafe_request_headers) {
    CHECK(streamfacts::headerAllowed("User-Agent", "V7 Player"));
    CHECK(!streamfacts::headerAllowed("Host", "example.com"));
    CHECK(!streamfacts::headerAllowed("Cookie", "session=abc\r\nInjected: yes"));
    CHECK(!streamfacts::headerAllowed("bad name", "value"));
}

TEST(stream_facts_normalizes_hls_video_range_case) {
    const std::string body =
        "\\xEF\\xBB\\xBF#EXTM3U\\n"
        "#EXT-X-STREAM-INF:BANDWIDTH=4200000,RESOLUTION=1920x1080,FRAME-RATE=25,CODECS=\\"hvc1.2.4.L120.B0\\",VIDEO-RANGE=hlg\\n"
        "1080-hlg.m3u8\\n"
        "#EXT-X-STREAM-INF:BANDWIDTH=6200000,RESOLUTION=1920x1080,FRAME-RATE=50,CODECS=\\"hvc1.2.4.L120.B0\\",VIDEO-RANGE=pq\\n"
        "1080-pq50.m3u8\\n";
    streamfacts::HlsMaster master;
    CHECK(streamfacts::parseHls(body, master));
    CHECK_EQ(master.variants.size(), (size_t) 2);
    CHECK_EQ(master.variants[0].range, std::string("hlg"));
    CHECK_EQ(streamfacts::variantFit(master.variants[0]), 1);
    CHECK_EQ(streamfacts::variantFit(master.variants[1]), 0);
}

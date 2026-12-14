// Defence-in-depth diagnostics export sanitization.
#include <string>

#include "check.h"
#include "../../src/app/diagnostics_export.h"

TEST(diagnostics_export_masks_urls_hosts_and_addresses) {
    const std::string safe = diagexport::sanitizeForExport(
        "2026-12-14T14:16:22.13Z Opening https://user:pass@example.com/live/123?token=secret 192.168.1.42 example.net");
    CHECK(safe.find("https://") == std::string::npos);
    CHECK(safe.find("user:pass") == std::string::npos);
    CHECK(safe.find("secret") == std::string::npos);
    CHECK(safe.find("example.com") == std::string::npos);
    CHECK(safe.find("192.168.1.42") == std::string::npos);
    CHECK(safe.find("example.net") == std::string::npos);
    CHECK(safe.find("2026-12-14T14:16:22.13Z") != std::string::npos);
    CHECK(safe.find("[URL]") != std::string::npos);
    CHECK(safe.find("[address]") != std::string::npos);
    CHECK(safe.find("[host]") != std::string::npos);
}

TEST(diagnostics_export_masks_ipv6_but_keeps_clock_times) {
    const std::string safe = diagexport::sanitizeForExport(
        "peer [2001:db8::1] connected at 12:30:40; gateway fe80::a00:27ff:fe4e:66a1");
    CHECK(safe.find("2001:db8::1") == std::string::npos);
    CHECK(safe.find("fe80::a00:27ff:fe4e:66a1") == std::string::npos);
    CHECK(safe.find("[address]") != std::string::npos);
    CHECK(safe.find("12:30:40") != std::string::npos);
}

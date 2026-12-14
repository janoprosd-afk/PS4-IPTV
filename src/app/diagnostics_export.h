// Safe, user-requested diagnostics export. URLs, hostnames and IP addresses are masked before writing.
#ifndef PS4IPTV_APP_DIAGNOSTICS_EXPORT_H
#define PS4IPTV_APP_DIAGNOSTICS_EXPORT_H

#include <string>

namespace diagexport {
    // Defence-in-depth sanitizer used by the export and host tests.
    std::string sanitizeForExport(const std::string &line);

    // Writes the recent, already-redacted application log to a local text file.
    bool writeSafeExport(const std::string &path, std::string *error = nullptr);
}

#endif // PS4IPTV_APP_DIAGNOSTICS_EXPORT_H

#include "diagnostics_export.h"

#include <cctype>
#include <vector>

#include "../platform/fs.h"
#include "../platform/log.h"
#include "../platform/redact.h"

namespace diagexport {

    namespace {
        bool startsNoCase(const std::string &s, size_t at, const char *prefix) {
            for (size_t i = 0; prefix[i]; ++i) {
                if (at + i >= s.size()) return false;
                const unsigned char a = (unsigned char) s[at + i];
                const unsigned char b = (unsigned char) prefix[i];
                if (std::tolower(a) != std::tolower(b)) return false;
            }
            return true;
        }

        bool urlAt(const std::string &s, size_t at) {
            static const char *const schemes[] = {
                "http://", "https://", "rtsp://", "rtmp://", "rtp://", "udp://", "tcp://", "ftp://", "mms://"
            };
            for (const char *scheme: schemes) if (startsNoCase(s, at, scheme)) return true;
            return false;
        }

        bool urlEnd(char c) {
            return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '"' || c == '\'' ||
                   c == '<' || c == '>' || c == ')' || c == ']' || c == '}';
        }

        bool addressToken(const std::string &token) {
            int dots = 0;
            bool digit = false;
            for (unsigned char c: token) {
                if (c == '.') { ++dots; continue; }
                if (c == ':' && digit) continue; // optional port after an IPv4 address
                if (c >= '0' && c <= '9') { digit = true; continue; }
                return false;
            }
            return digit && dots == 3;
        }

        bool ipv6AddressToken(const std::string &token) {
            // IPv6 literals are not covered by the IPv4 dotted-quad check. Accept only hex/colon/dot
            // characters and require either compression (::) or at least four colons; this avoids
            // treating ordinary HH:MM:SS timestamps as addresses.
            int colons = 0;
            bool hexDigit = false;
            for (unsigned char c: token) {
                if (c == ':') { ++colons; continue; }
                if (c == '.') continue; // IPv4-mapped IPv6
                if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')) {
                    hexDigit = true;
                    continue;
                }
                return false;
            }
            return hexDigit && (token.find("::") != std::string::npos || colons >= 4);
        }

        bool hostToken(const std::string &token) {
            if (token.empty() || token.find('/') != std::string::npos || token.find('\\') != std::string::npos ||
                token.find('.') == std::string::npos) return false;
            const size_t colon = token.find(':');
            const std::string host = token.substr(0, colon);
            const size_t dot = host.rfind('.');
            if (dot == std::string::npos) return false;
            const std::string suffix = host.substr(dot + 1);
            if (suffix.size() < 2 || suffix.size() > 24) return false;
            for (unsigned char c: suffix) {
                if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) return false;
            }
            bool alpha = false;
            for (unsigned char c: host) {
                if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) alpha = true;
                if (!std::isalnum(c) && c != '.' && c != '-' && c != '_') return false;
            }
            return alpha;
        }

        bool tokenEnd(char c) {
            return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '"' || c == '\'' ||
                   c == ',' || c == ';' || c == '(' || c == ')' || c == '[' || c == ']' ||
                   c == '{' || c == '}' || c == '<' || c == '>';
        }
    }

    std::string sanitizeForExport(const std::string &input) {
        const std::string text = redact::apply(input);
        std::string out;
        out.reserve(text.size());
        size_t i = 0;
        while (i < text.size()) {
            if (urlAt(text, i)) {
                out += "[URL]";
                i += 1;
                while (i < text.size() && !urlEnd(text[i])) ++i;
                continue;
            }
            if (tokenEnd(text[i])) {
                out += text[i++];
                continue;
            }
            size_t end = i;
            while (end < text.size() && !tokenEnd(text[end])) ++end;
            const std::string token = text.substr(i, end - i);
            // Defence in depth: redact the whole token even if the credential redactor changed the URL's scheme.
            if (token.find("://") != std::string::npos || token.find("www.") == 0 ||
                (token.find('/') != std::string::npos && token.find('.') != std::string::npos)) out += "[URL]";
            else if (addressToken(token) || ipv6AddressToken(token)) out += "[address]";
            else if (hostToken(token)) out += "[host]";
            else out += token;
            i = end;
        }
        return out;
    }

    bool writeSafeExport(const std::string &path, std::string *error) {
        const std::vector<std::string> lines = diag::recent(1200);
        std::string output = "V7 Player safe diagnostics export\n";
        output += "URLs, hostnames and IP addresses are masked. Credentials are redacted.\n\n";
        for (const std::string &line: lines) {
            output += sanitizeForExport(line);
            output += '\n';
        }
        if (!fs::writeFileAtomic(path, output, error)) return false;
        return true;
    }
}

// curl's Curl_copy_header_value (lib/http.c): returns an allocated copy of a header's value, trimmed on both sides.
#include <string.h>

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
extern const unsigned char g_00000001416A8950[128];   // 0x00000001416A8950
char* sub_000000014156F468(char* pString, int nCharacter);   // 0x000000014156F468

inline int ISSPACE(char c) { unsigned char u = (unsigned char)c; if (u >= 0x80) return 0; return g_00000001416A8950[u] & 8; }

// 0x0000000140B994F0
char* Curl_copy_header_value(const char* header)
{
    while (*header && *header != ':')
        ++header;
    if (*header)
        ++header;

    const char* start = header;
    while (*start && ISSPACE(*start))
        ++start;

    const char* end = sub_000000014156F468((char*)start, '\r');
    if (!end)
        end = sub_000000014156F468((char*)start, '\n');
    if (!end)
        end = sub_000000014156F468((char*)start, '\0');
    if (!end)
        return nullptr;

    while (end > start && ISSPACE(*end))
        --end;

    size_t len = end - start + 1;
    char* value = (char*)gpfn_0000000141998558(len + 1);
    if (!value)
        return nullptr;
    memcpy(value, start, len);
    value[len] = 0;
    return value;
}

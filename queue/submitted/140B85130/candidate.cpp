// curl's cookie.c: one cookie as a Netscape cookie-file line.
char* sub_0000000140B96810(const char* szFormat, ...);   // 0x0000000140B96810
// iblis: differs curl's aprintf returns the allocated line

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char g_000000014171D2C4[];   // 0x000000014171D2C4
extern const char g_0000000141718E18[];   // 0x0000000141718E18
extern const char g_0000000141781BF0[];   // 0x0000000141781BF0

struct Cookie_140B85130
{
    Cookie_140B85130* next;                 // 0x00
    char* name;                             // 0x08
    char* value;                            // 0x10
    char* path;                             // 0x18
    char* spath;                            // 0x20
    char* domain;                           // 0x28
    long long expires;                      // 0x30
    char* expirestr;                        // 0x38
    char* version;                          // 0x40
    char* maxage;                           // 0x48
    bool tailmatch;                         // 0x50
    bool secure;                            // 0x51
    bool livecookie;                        // 0x52
    bool httponly;                          // 0x53
};

// g_00000001415F6C40 is "", g_000000014171D2C4 is "/", g_0000000141718E18 is "." and g_0000000141781BF0 is the
// "%s%s%s\t%s\t%s\t%s\t%I64d\t%s\t%s" line format.
// 0x0000000140B85130
char* sub_0000000140B85130(const Cookie_140B85130* co)
{
    return sub_0000000140B96810(
        g_0000000141781BF0,
        co->httponly ? "#HttpOnly_" : g_00000001415F6C40,
        (co->tailmatch && co->domain && co->domain[0] != '.') ? g_0000000141718E18 : g_00000001415F6C40,
        co->domain ? co->domain : "unknown",
        co->tailmatch ? "TRUE" : "FALSE",
        co->path ? co->path : g_000000014171D2C4,
        co->secure ? "TRUE" : "FALSE",
        co->expires,
        co->name,
        co->value ? co->value : g_00000001415F6C40);
}

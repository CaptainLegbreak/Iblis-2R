// iblis: lang:c
// libcurl zonefrom_url: reads the URL's zone id (curl_url_get inlined: a copy of the stored string) and sets the
// connection's scope id from its number, or from the interface name through if_nametoindex when it is loaded.
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
extern void* g_0000000141CFBEA0;   // 0x0000000141CFBEA0
typedef unsigned int (__stdcall* IfNameToIndexFn)(const char* szName);

long sub_00000001414F3AE8(const char* pString, char** ppEnd, int nBase);   // 0x00000001414F3AE8
int* __cdecl _errno(void);
char* __cdecl strerror(int nError);

typedef struct Easy_140B0D990 Easy_140B0D990;
void sub_0000000140B06A00(Easy_140B0D990* data, const char* fmt, ...);   // 0x0000000140B06A00
extern const char g_0000000141694EB8[];   // 0x0000000141694EB8

typedef struct Url_140B0D990
{
    char pad00[0x28];
    char* zoneid;                           // 0x28
} Url_140B0D990;

typedef struct Conn_140B0D990
{
    char pad00[0x90];
    unsigned int scope_id;                  // 0x90
} Conn_140B0D990;

// curl_url_get for CURLUPART_ZONEID, inlined.
static __inline int url_get_zoneid_140B0D990(Url_140B0D990* u, char** part)
{
    char* ptr;
    if (!u)
        return 1;
    *part = 0;
    ptr = u->zoneid;
    if (ptr)
    {
        *part = gpfn_00000001418A8DF8(ptr);
        if (!*part)
            return 7;
        return 0;
    }
    return 13;
}

// 0x0000000140B0D990
void sub_0000000140B0D990(Url_140B0D990* uh, Easy_140B0D990* data, Conn_140B0D990* conn, void* pUnused)
{
    char* zoneid;
    char* endp;
    int uc = url_get_zoneid_140B0D990(uh, &zoneid);
    if (!uc && zoneid)
    {
        unsigned long scope = (unsigned long)sub_00000001414F3AE8(zoneid, &endp, 10);
        if (!*endp && (scope < 0xFFFFFFFF))
            conn->scope_id = (unsigned int)scope;
        else if (g_0000000141CFBEA0)
        {
            unsigned int scopeidx = ((IfNameToIndexFn)g_0000000141CFBEA0)(zoneid);
            if (!scopeidx)
                sub_0000000140B06A00(data, g_0000000141694EB8, zoneid, strerror(*_errno()));
            else
                conn->scope_id = scopeidx;
        }
        gpfn_00000001418A86E8(zoneid);
    }
}

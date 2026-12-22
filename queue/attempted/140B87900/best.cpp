// iblis: lang:c
// libcurl zonefrom_url: reads the URL's zone id (curl_url_get inlined: a copy of the stored string) and sets the
// connection's scope id from its number, or from the interface name through if_nametoindex when it is loaded.
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
extern void* g_0000000141DEB0D0;   // 0x0000000141DEB0D0
typedef unsigned int (__stdcall* IfNameToIndexFn)(const char* szName);

long sub_0000000141582208(const char* pString, char** ppEnd, int nBase);   // 0x0000000141582208
int* __cdecl _errno(void);
char* __cdecl strerror(int nError);

typedef struct Easy_140B87900 Easy_140B87900;
void sub_0000000140B80970(Easy_140B87900* data, const char* fmt, ...);   // 0x0000000140B80970
extern const char g_00000001417820D8[];   // 0x00000001417820D8

typedef struct Url_140B87900
{
    char pad00[0x28];
    char* zoneid;                           // 0x28
} Url_140B87900;

typedef struct Conn_140B87900
{
    char pad00[0x90];
    unsigned int scope_id;                  // 0x90
} Conn_140B87900;

// curl_url_get for CURLUPART_ZONEID, inlined.
static __inline int url_get_zoneid_140B87900(Url_140B87900* u, char** part)
{
    char* ptr;
    if (!u)
        return 1;
    *part = 0;
    ptr = u->zoneid;
    if (ptr)
    {
        *part = gpfn_0000000141997938(ptr);
        if (!*part)
            return 7;
        return 0;
    }
    return 13;
}

// 0x0000000140B87900
void sub_0000000140B87900(Url_140B87900* uh, Easy_140B87900* data, Conn_140B87900* conn, void* pUnused)
{
    char* zoneid;
    char* endp;
    int uc = url_get_zoneid_140B87900(uh, &zoneid);
    if (!uc && zoneid)
    {
        unsigned long scope = (unsigned long)sub_0000000141582208(zoneid, &endp, 10);
        if (!*endp && (scope < 0xFFFFFFFF))
            conn->scope_id = (unsigned int)scope;
        else if (g_0000000141DEB0D0)
        {
            unsigned int scopeidx = ((IfNameToIndexFn)g_0000000141DEB0D0)(zoneid);
            if (!scopeidx)
                sub_0000000140B80970(data, g_00000001417820D8, zoneid, strerror(*_errno()));
            else
                conn->scope_id = scopeidx;
        }
        gpfn_0000000141997548(zoneid);
    }
}

// iblis: lang:c
// curl_url_get of libcurl's lib/urlapi.c, with Curl_urldecode (lib/escape.c) and Curl_isxdigit inlined.
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
typedef void (*FreeFunc)(void* pMemory);
typedef char* (*D2StrdupCallback)(const char* szText);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938
extern const unsigned char g_00000001416A8950[128];   // 0x00000001416A8950

typedef struct Curl_handler_140BA3270
{
    const char* scheme;                     // 0x00
    void* apFunctions[14];                  // 0x08
    long defport;                           // 0x78
    long aProtocol;                         // 0x7C
    unsigned int family;                    // 0x80
    unsigned int flags;                     // 0x84
} Curl_handler_140BA3270;

typedef struct Curl_URL_140BA3270
{
    char* scheme;       // 0x00
    char* user;         // 0x08
    char* password;     // 0x10
    char* options;      // 0x18
    char* host;         // 0x20
    char* zoneid;       // 0x28
    char* port;         // 0x30
    char* path;         // 0x38
    char* query;        // 0x40
    char* fragment;     // 0x48
    char* scratch;      // 0x50
    char* temppath;     // 0x58
    long portnum;       // 0x60
} Curl_URL_140BA3270;

const Curl_handler_140BA3270* sub_0000000140B87890(const char* pName);   // 0x0000000140B87890
int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0
char* sub_0000000140B96810(const char* szFormat, ...);   // 0x0000000140B96810
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) int sub_0000000140BA0270(const char* pName, const char* pOther);   // 0x0000000140BA0270
long sub_0000000141582208(const char* pText, char** ppEnd, int nBase);   // 0x0000000141582208

typedef enum
{
    CURLUPART_URL,
    CURLUPART_SCHEME,
    CURLUPART_USER,
    CURLUPART_PASSWORD,
    CURLUPART_OPTIONS,
    CURLUPART_HOST,
    CURLUPART_PORT,
    CURLUPART_PATH,
    CURLUPART_QUERY,
    CURLUPART_FRAGMENT,
    CURLUPART_ZONEID
} CURLUPart;

typedef enum
{
    CURLUE_OK,
    CURLUE_BAD_HANDLE,
    CURLUE_BAD_PARTPOINTER,
    CURLUE_MALFORMED_INPUT,
    CURLUE_BAD_PORT_NUMBER,
    CURLUE_UNSUPPORTED_SCHEME,
    CURLUE_URLDECODE,
    CURLUE_OUT_OF_MEMORY,
    CURLUE_USER_NOT_ALLOWED,
    CURLUE_UNKNOWN_PART,
    CURLUE_NO_SCHEME,
    CURLUE_NO_USER,
    CURLUE_NO_PASSWORD,
    CURLUE_NO_OPTIONS,
    CURLUE_NO_HOST,
    CURLUE_NO_PORT,
    CURLUE_NO_QUERY,
    CURLUE_NO_FRAGMENT
} CURLUcode;

typedef enum
{
    CURLE_OK = 0,
    CURLE_URL_MALFORMAT = 3,
    CURLE_OUT_OF_MEMORY = 27
} CURLcode_140BA3270;

enum
{
    CURLU_DEFAULT_PORT = 1 << 0,
    CURLU_NO_DEFAULT_PORT = 1 << 1,
    CURLU_DEFAULT_SCHEME = 1 << 2,
    CURLU_URLDECODE = 1 << 6,
    PROTOPT_URLOPTIONS = 1 << 10
};

static __inline bool Curl_isxdigit(int c)
{
    if ((c < 0) || (c > 0x7f))
        return 0;
    return g_00000001416A8950[c] & 0x44;
}
#define ISXDIGIT(x) (Curl_isxdigit((int)((unsigned char)x)))

static __inline CURLcode_140BA3270 Curl_urldecode(void* data, const char* string, size_t length, char** ostring, size_t* olen, bool reject_ctrl)
{
    size_t strindex = 0;
    unsigned long hex;

    size_t alloc = (length ? length : strlen(string)) + 1;
    char* ns = (char*)gpfn_0000000141998558(alloc);
    if (!ns)
        return CURLE_OUT_OF_MEMORY;

    while (--alloc > 0)
    {
        unsigned char in = *string;
        if (('%' == in) && (alloc > 2) && ISXDIGIT(string[1]) && ISXDIGIT(string[2]))
        {
            char hexstr[3];
            char* ptr;
            hexstr[0] = string[1];
            hexstr[1] = string[2];
            hexstr[2] = 0;
            hex = sub_0000000141582208(hexstr, &ptr, 16);
            in = (unsigned char)(hex & (unsigned long)0xFF);
            string += 2;
            alloc -= 2;
        }
        if (reject_ctrl && (in < 0x20))
        {
            gpfn_0000000141997548(ns);
            return CURLE_URL_MALFORMAT;
        }
        ns[strindex++] = in;
        string++;
    }
    ns[strindex] = 0;
    if (olen)
        *olen = strindex;
    *ostring = ns;
    return CURLE_OK;
}

// 0x0000000140BA3270
CURLUcode sub_0000000140BA3270(Curl_URL_140BA3270* u, CURLUPart what, char** part, unsigned int flags)
{
    char* ptr;
    CURLUcode ifmissing = CURLUE_UNKNOWN_PART;
    char portbuf[7];
    bool urldecode = (flags & CURLU_URLDECODE) ? 1 : 0;
    bool plusdecode = false;
    if (!u)
        return CURLUE_BAD_HANDLE;
    if (!part)
        return CURLUE_BAD_PARTPOINTER;
    *part = NULL;

    switch (what)
    {
    case CURLUPART_SCHEME:
        ptr = u->scheme;
        ifmissing = CURLUE_NO_SCHEME;
        urldecode = false;
        break;
    case CURLUPART_USER:
        ptr = u->user;
        ifmissing = CURLUE_NO_USER;
        break;
    case CURLUPART_PASSWORD:
        ptr = u->password;
        ifmissing = CURLUE_NO_PASSWORD;
        break;
    case CURLUPART_OPTIONS:
        ptr = u->options;
        ifmissing = CURLUE_NO_OPTIONS;
        break;
    case CURLUPART_HOST:
        ptr = u->host;
        ifmissing = CURLUE_NO_HOST;
        break;
    case CURLUPART_ZONEID:
        ptr = u->zoneid;
        break;
    case CURLUPART_PORT:
        ptr = u->port;
        ifmissing = CURLUE_NO_PORT;
        urldecode = false;
        if (!ptr && (flags & CURLU_DEFAULT_PORT) && u->scheme)
        {
            const Curl_handler_140BA3270* h = sub_0000000140B87890(u->scheme);
            if (h)
            {
                sub_0000000140B966C0(portbuf, sizeof(portbuf), "%ld", h->defport);
                ptr = portbuf;
            }
        }
        else if (ptr && u->scheme)
        {
            const Curl_handler_140BA3270* h = sub_0000000140B87890(u->scheme);
            if (h && (h->defport == u->portnum) && (flags & CURLU_NO_DEFAULT_PORT))
                ptr = NULL;
        }
        break;
    case CURLUPART_PATH:
        ptr = u->path;
        if (!ptr)
        {
            ptr = u->path = gpfn_0000000141997938("/");
            if (!u->path)
                return CURLUE_OUT_OF_MEMORY;
        }
        break;
    case CURLUPART_QUERY:
        ptr = u->query;
        ifmissing = CURLUE_NO_QUERY;
        plusdecode = urldecode;
        break;
    case CURLUPART_FRAGMENT:
        ptr = u->fragment;
        ifmissing = CURLUE_NO_FRAGMENT;
        break;
    case CURLUPART_URL:
    {
        char* url;
        char* scheme = u->scheme;
        char* options = u->options;
        char* port = u->port;
        char* allochost;
        if (scheme && sub_0000000140BA0270("file", scheme))
        {
            url = sub_0000000140B96810("file://%s%s%s", u->path, u->fragment ? "#" : "", u->fragment ? u->fragment : "");
        }
        else if (!u->host)
            return CURLUE_NO_HOST;
        else
        {
            const Curl_handler_140BA3270* h = NULL;
            if (!scheme)
            {
                if (flags & CURLU_DEFAULT_SCHEME)
                    scheme = (char*)"https";
                else
                    return CURLUE_NO_SCHEME;
            }

            h = sub_0000000140B87890(scheme);
            if (!port && (flags & CURLU_DEFAULT_PORT))
            {
                if (h)
                {
                    sub_0000000140B966C0(portbuf, sizeof(portbuf), "%ld", h->defport);
                    port = portbuf;
                }
            }
            else if (port)
            {
                if (h && (h->defport == u->portnum) && (flags & CURLU_NO_DEFAULT_PORT))
                    port = NULL;
            }

            if (h && !(h->flags & PROTOPT_URLOPTIONS))
                options = NULL;

            allochost = NULL;
            if ((u->host[0] == '[') && u->zoneid)
            {
                size_t hostlen = strlen(u->host);
                size_t alen = hostlen + 3 + strlen(u->zoneid) + 1;
                allochost = (char*)gpfn_0000000141998558(alen);
                if (!allochost)
                    return CURLUE_OUT_OF_MEMORY;
                memcpy(allochost, u->host, hostlen - 1);
                sub_0000000140B966C0(&allochost[hostlen - 1], alen - hostlen + 1, "%%25%s]", u->zoneid);
            }

            url = sub_0000000140B96810("%s://%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s",
                scheme,
                u->user ? u->user : "",
                u->password ? ":" : "",
                u->password ? u->password : "",
                options ? ";" : "",
                options ? options : "",
                (u->user || u->password || options) ? "@" : "",
                allochost ? allochost : u->host,
                port ? ":" : "",
                port ? port : "",
                (u->path && (u->path[0] != '/')) ? "/" : "",
                u->path ? u->path : "/",
                (u->query && u->query[0]) ? "?" : "",
                (u->query && u->query[0]) ? u->query : "",
                u->fragment ? "#" : "",
                u->fragment ? u->fragment : "");
            gpfn_0000000141997548(allochost);
        }
        if (!url)
            return CURLUE_OUT_OF_MEMORY;
        *part = url;
        return CURLUE_OK;
    }
    default:
        ptr = NULL;
        break;
    }
    if (ptr)
    {
        *part = gpfn_0000000141997938(ptr);
        if (!*part)
            return CURLUE_OUT_OF_MEMORY;
        if (plusdecode)
        {
            char* plus;
            for (plus = *part; *plus; ++plus)
            {
                if (*plus == '+')
                    *plus = ' ';
            }
        }
        if (urldecode)
        {
            char* decoded;
            size_t dlen;
            CURLcode_140BA3270 res = Curl_urldecode(NULL, *part, 0, &decoded, &dlen, true);
            gpfn_0000000141997548(*part);
            if (res)
            {
                *part = NULL;
                return CURLUE_URLDECODE;
            }
            *part = decoded;
        }
        return CURLUE_OK;
    }
    else
        return ifmissing;
}

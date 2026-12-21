// libcurl (lib/urlapi.c): hostname_check, built without IPv6: validates a bracketed IPv6 literal (with an optional
// "%zone" id, stored in the URL handle) or rejects spaces in a plain host name.
extern "C" unsigned long long __cdecl strlen(const char* s);
#pragma intrinsic(strlen)
extern "C" unsigned long long __cdecl strspn(const char* s, const char* accept);
extern "C" unsigned long long __cdecl strcspn(const char* s, const char* reject);
extern "C" int __cdecl strncmp(const char* a, const char* b, unsigned long long n);

typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938

enum CURLUcode
{
    CURLUE_OK = 0,
    CURLUE_MALFORMED_INPUT = 3,
    CURLUE_OUT_OF_MEMORY = 7,
    CURLUE_NO_HOST = 14
};

struct Curl_URL_140BA25C0
{
    char* scheme;       // 0x00
    char* user;         // 0x08
    char* password;     // 0x10
    char* options;      // 0x18
    char* host;         // 0x20
    char* zoneid;       // 0x28
};

// 0x0000000140BA25C0
CURLUcode sub_0000000140BA25C0(Curl_URL_140BA25C0* u, char* hostname)
{
    unsigned long long len;
    unsigned long long hlen = strlen(hostname);

    if (hostname[0] == '[')
    {
        const char* l = "0123456789abcdefABCDEF:.";
        if (hlen < 4) /* '[::]' is the shortest possible valid string */
            return CURLUE_MALFORMED_INPUT;
        hostname++;
        hlen -= 2;

        if (hostname[hlen] != ']')
            return CURLUE_MALFORMED_INPUT;

        /* only valid letters are ok */
        len = strspn(hostname, l);
        if (hlen != len)
        {
            hlen = len;
            if (hostname[len] == '%')
            {
                /* this could now be '%[zone id]' */
                char zoneid[16];
                int i = 0;
                char* h = &hostname[len + 1];
                /* pass '25' if present and is a url encoded percent sign */
                if (!strncmp(h, "25", 2) && h[2] && (h[2] != ']'))
                    h += 2;
                while (*h && (*h != ']') && (i < 15))
                    zoneid[i++] = *h++;
                if (!i || (']' != *h))
                    return CURLUE_MALFORMED_INPUT;
                zoneid[i] = 0;
                u->zoneid = gpfn_0000000141997938(zoneid);
                if (!u->zoneid)
                    return CURLUE_OUT_OF_MEMORY;
                hostname[len] = ']'; /* insert end bracket */
                hostname[len + 1] = 0; /* terminate the hostname */
            }
            else
                return CURLUE_MALFORMED_INPUT;
            /* hostname is fine */
        }
    }
    else
    {
        /* letters from the second string is not ok */
        len = strcspn(hostname, " ");
        if (hlen != len)
            /* hostname with bad content */
            return CURLUE_MALFORMED_INPUT;
    }
    if (!hostname[0])
        return CURLUE_NO_HOST;
    return CURLUE_OK;
}

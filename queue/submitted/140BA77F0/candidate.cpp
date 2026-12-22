// iblis: lang:c
// libcurl's mqtt_get_topic (lib/mqtt.c, 7.7x), with Curl_urldecode (lib/escape.c) and Curl_isxdigit
// (lib/curl_ctype.c) inlined.
#include <stddef.h>
#include <string.h>

typedef enum { CURLE_OK = 0, CURLE_URL_MALFORMAT = 3, CURLE_OUT_OF_MEMORY = 27 } CURLcode;

struct Curl_easy
{
    char aUnknown0000[0x11D8];
    char* path;                         /* 0x11D8 state.up.path */
};

void Curl_failf(struct Curl_easy* data, const char* fmt, ...);   // 0x0000000140B80AC0
long sub_0000000141582208(const char* pString, char** ppEnd, int nBase);   // 0x0000000141582208
typedef void* (*curl_malloc_callback)(size_t size);
extern curl_malloc_callback gpfn_0000000141998558;   // 0x0000000141998558
extern const unsigned char g_00000001416A8950[128];   // 0x00000001416A8950

#define _D (1 << 2)
#define _X (1 << 6)

static __inline int Curl_isxdigit(int c)
{
    if ((c < 0) || (c >= 0x80))
        return 0;
    return (g_00000001416A8950[c] & (_D | _X));
}
#define ISXDIGIT(x) (Curl_isxdigit((int)((unsigned char)x)))

static __inline CURLcode Curl_urldecode(struct Curl_easy* data, const char* string, size_t length, char** ostring, size_t* olen)
{
    size_t alloc;
    char* ns;
    size_t strindex = 0;
    unsigned long hex;

    alloc = (length ? length : strlen(string)) + 1;
    ns = (char*)gpfn_0000000141998558(alloc);

    if (!ns)
        return CURLE_OUT_OF_MEMORY;

    while (--alloc > 0) {
        unsigned char in = *string;
        if (('%' == in) && (alloc > 2) && ISXDIGIT(string[1]) && ISXDIGIT(string[2])) {
            /* this is two hexadecimal digits following a '%' */
            char hexstr[3];
            char* ptr;
            hexstr[0] = string[1];
            hexstr[1] = string[2];
            hexstr[2] = 0;

            hex = sub_0000000141582208(hexstr, &ptr, 16);

            in = (unsigned char)hex; /* this long is never bigger than 255 anyway */

            string += 2;
            alloc -= 2;
        }

        ns[strindex++] = in;
        string++;
    }
    ns[strindex] = 0; /* terminate it */

    if (olen)
        /* store output size */
        *olen = strindex;

    /* store output string */
    *ostring = ns;

    return CURLE_OK;
}

// 0x0000000140BA77F0
CURLcode sub_0000000140BA77F0(struct Curl_easy* data, char** topic, size_t* topiclen)
{
    CURLcode result = CURLE_OK;
    char* path = data->path;

    if (strlen(path) > 1) {
        result = Curl_urldecode(data, path + 1, 0, topic, topiclen);
    }
    else {
        Curl_failf(data, "Error: No topic specified.");
        result = CURLE_URL_MALFORMAT;
    }
    return result;
}

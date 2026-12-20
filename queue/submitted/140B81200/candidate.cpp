// iblis: lang:c
// libcurl's Curl_debug (lib/sendf.c, 7.6x), with Curl_set_in_callback (lib/multi.c) inlined.
#include <stdio.h>
#include <stddef.h>

typedef enum
{
    CURLINFO_TEXT = 0,
    CURLINFO_HEADER_IN,
    CURLINFO_HEADER_OUT,
    CURLINFO_DATA_IN,
    CURLINFO_DATA_OUT,
    CURLINFO_SSL_DATA_IN,
    CURLINFO_SSL_DATA_OUT,
    CURLINFO_END
} curl_infotype;

struct Curl_easy;
typedef int (*curl_debug_callback)(struct Curl_easy* handle, curl_infotype type, char* data, size_t size, void* userptr);

struct Curl_multi
{
    char aUnknown000[0x18A];
    unsigned char in_callback;          /* 0x18A */
};

struct Curl_easy
{
    char aUnknown000[0xD8];
    struct Curl_multi* multi;           /* 0x0D8 */
    struct Curl_multi* multi_easy;      /* 0x0E0 */
    char aUnknown0E8[0x1D8 - 0xE8];
    FILE* err;                          /* 0x1D8 set.err */
    void* debugdata;                    /* 0x1E0 set.debugdata */
    char aUnknown1E8[0x288 - 0x1E8];
    curl_debug_callback fdebug;         /* 0x288 set.fdebug */
    char aUnknown290[0xAE1 - 0x290];
    unsigned char verbose;              /* 0xAE1 set.verbose */
};

static void Curl_set_in_callback(struct Curl_easy* data, unsigned char value)
{
    /* might get called when there is no data pointer! */
    if (data)
    {
        if (data->multi_easy)
            data->multi_easy->in_callback = value;
        else if (data->multi)
            data->multi->in_callback = value;
    }
}

// 0x0000000140B81200
int Curl_debug(struct Curl_easy* data, curl_infotype type, char* ptr, size_t size)
{
    int rc = 0;
    if (data->verbose)
    {
        static const char s_infotype[CURLINFO_END][3] = { "* ", "< ", "> ", "{ ", "} ", "{ ", "} " };
        if (data->fdebug)
        {
            Curl_set_in_callback(data, 1);
            rc = (*data->fdebug)(data, type, ptr, size, data->debugdata);
            Curl_set_in_callback(data, 0);
        }
        else
        {
            switch (type)
            {
            case CURLINFO_TEXT:
            case CURLINFO_HEADER_OUT:
            case CURLINFO_HEADER_IN:
                fwrite(s_infotype[type], 2, 1, data->err);
                fwrite(ptr, size, 1, data->err);
                break;
            default: /* nada */
                break;
            }
        }
    }
    return rc;
}

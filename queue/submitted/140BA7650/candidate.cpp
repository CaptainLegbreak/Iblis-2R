// iblis: lang:c
// libcurl's mqtt_send (lib/mqtt.c, 7.7x), with Curl_write (lib/sendf.c), Curl_debug (lib/sendf.c),
// Curl_set_in_callback (lib/multi.c) and Curl_memdup (lib/strdup.c) inlined.
#include <stdio.h>
#include <stddef.h>
#include <string.h>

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

typedef enum
{
    CURLE_OK = 0,
    CURLE_OUT_OF_MEMORY = 27,
    CURLE_SEND_ERROR = 55,
    CURLE_AGAIN = 81
} CURLcode;

typedef unsigned long long curl_socket_t;
typedef long long ssize_t;

#define FIRSTSOCKET     0
#define SECONDARYSOCKET 1

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

struct Curl_easy;
typedef int (*curl_debug_callback)(struct Curl_easy* handle, curl_infotype type, char* data, size_t size, void* userptr);
typedef ssize_t (*Curl_send)(struct Curl_easy* data, int sockindex, const void* buf, size_t len, CURLcode* err);

struct Curl_multi
{
    char aUnknown000[0x18A];
    unsigned char in_callback;          /* 0x18A */
};

struct connectdata
{
    char aUnknown000[0x1F0];
    curl_socket_t sock[2];              /* 0x1F0 */
    char aUnknown200[0x228 - 0x200];
    Curl_send send[2];                  /* 0x228 */
};

struct MQTT
{
    char* sendleftovers;                /* 0x00 */
    size_t nsend;                       /* 0x08 */
};

struct Curl_easy
{
    char aUnknown000[0x18];
    struct connectdata* conn;           /* 0x018 */
    char aUnknown020[0xD8 - 0x20];
    struct Curl_multi* multi;           /* 0x0D8 */
    struct Curl_multi* multi_easy;      /* 0x0E0 */
    char aUnknown0E8[0x1B8 - 0xE8];
    struct MQTT* mqtt;                  /* 0x1B8 req.p.mqtt */
    char aUnknown1C0[0x1D8 - 0x1C0];
    FILE* err;                          /* 0x1D8 set.err */
    void* debugdata;                    /* 0x1E0 set.debugdata */
    char aUnknown1E8[0x288 - 0x1E8];
    curl_debug_callback fdebug;         /* 0x288 set.fdebug */
    char aUnknown290[0xAE1 - 0x290];
    unsigned char verbose;              /* 0xAE1 set.verbose */
};

static void Curl_set_in_callback_mqtt(struct Curl_easy* data, unsigned char value)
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

static void Curl_debug_mqtt(struct Curl_easy* data, curl_infotype type, char* ptr, size_t size)
{
    if (data->verbose)
    {
        static const char s_infotype[CURLINFO_END][3] = { "* ", "< ", "> ", "{ ", "} ", "{ ", "} " };
        if (data->fdebug)
        {
            Curl_set_in_callback_mqtt(data, 1);
            (void)(*data->fdebug)(data, type, ptr, size, data->debugdata);
            Curl_set_in_callback_mqtt(data, 0);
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
}

static CURLcode Curl_write_mqtt(struct Curl_easy* data, curl_socket_t sockfd, const void* mem, size_t len, ssize_t* written)
{
    ssize_t bytes_written;
    CURLcode result = CURLE_OK;
    struct connectdata* conn = data->conn;
    int num = (sockfd == conn->sock[SECONDARYSOCKET]);

    bytes_written = conn->send[num](data, num, mem, len, &result);

    *written = bytes_written;
    if (bytes_written >= 0)
        /* we completely ignore the curlcode value when subzero is not returned */
        return CURLE_OK;

    /* handle CURLE_AGAIN or a send failure */
    switch (result)
    {
    case CURLE_AGAIN:
        *written = 0;
        return CURLE_OK;

    case CURLE_OK:
        /* general send failure */
        return CURLE_SEND_ERROR;

    default:
        /* we got a specific curlcode, forward it */
        return result;
    }
}

static void* Curl_memdup_mqtt(const void* src, size_t length)
{
    void* buffer = gpfn_0000000141998558(length);
    if (!buffer)
        return NULL; /* fail */

    memcpy(buffer, src, length);

    return buffer;
}

// 0x0000000140BA7650
CURLcode mqtt_send(struct Curl_easy* data, char* buf, size_t len)
{
    CURLcode result = CURLE_OK;
    struct connectdata* conn = data->conn;
    curl_socket_t sockfd = conn->sock[FIRSTSOCKET];
    struct MQTT* mq = data->mqtt;
    ssize_t n;
    result = Curl_write_mqtt(data, sockfd, buf, len, &n);
    if (!result)
        Curl_debug_mqtt(data, CURLINFO_HEADER_OUT, buf, (size_t)n);
    if (len != (size_t)n)
    {
        size_t nsend = len - n;
        char* sendleftovers = Curl_memdup_mqtt(&buf[n], nsend);
        if (!sendleftovers)
            return CURLE_OUT_OF_MEMORY;
        mq->sendleftovers = sendleftovers;
        mq->nsend = nsend;
    }
    return result;
}

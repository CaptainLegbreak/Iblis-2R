// libcurl's Curl_http_setup_conn (lib/http.c, 7.7x), with Curl_mime_initpart and mimesetstate inlined. This
// build has no HTTP/2, so the non-HTTP/3 branch has nothing left to set up.
#include <cstring>

typedef void* (*sub_0000000140BA64F0_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140BA64F0_Alloc g_0000000141997AF8;   // 0x0000000141997AF8

void Curl_failf(void* data, const char* fmt, ...);   // 0x0000000140B80AC0
// iblis: differs the same function, seen through the types this unit names

enum CURLcode
{
    CURLE_OK = 0,
    CURLE_URL_MALFORMAT = 3,
    CURLE_OUT_OF_MEMORY = 27
};

#define CURL_HTTP_VERSION_3 30
#define PROTOPT_SSL (1 << 0)
#define TRNSPRT_QUIC 5

struct mime_state_140B99410
{
    int state;                                      // 0x00
    void* ptr;                                      // 0x08
    long long offset;                               // 0x10
};

struct curl_mimepart_140B99410
{
    void* easy;                                     // 0x00
    void* parent;                                   // 0x08
    curl_mimepart_140B99410* nextpart;              // 0x10
    char aUnknown18[0x68];                          // 0x18
    mime_state_140B99410 state;                     // 0x80
    char aUnknown98[0x120];                         // 0x98
    unsigned long long lastreadstatus;              // 0x1B8
};

struct HTTP_140B99410
{
    char aUnknown00[0x20];                          // 0x00
    curl_mimepart_140B99410 form;                   // 0x20
    char aUnknown1E0[0x228 - 0x1E0];                // 0x1E0
};

struct Curl_handler_140B99410
{
    char aUnknown00[0x84];                          // 0x00
    unsigned int flags;                             // 0x84
};

struct connectdata_140B99410
{
    char aUnknown00[0x94];                          // 0x00
    int transport;                                  // 0x94
    char aUnknown98[0x3E8 - 0x98];                  // 0x98
    const Curl_handler_140B99410* handler;          // 0x3E8
};

struct Curl_easy_140B99410
{
    char aUnknown000[0x1B8];                        // 0x000
    HTTP_140B99410* http;                           // 0x1B8 (req.p.http)
    char aUnknown1C0[0x574 - 0x1C0];                // 0x1C0
    int httpwant;                                   // 0x574 (state.httpwant)
};

static inline void mimesetstate(mime_state_140B99410* state, int tok, void* ptr)
{
    state->state = tok;
    state->ptr = ptr;
    state->offset = 0;
}

static inline void Curl_mime_initpart(curl_mimepart_140B99410* part, Curl_easy_140B99410* easy)
{
    memset((char*)part, 0, sizeof(*part));
    part->easy = easy;
    mimesetstate(&part->state, 0, nullptr);
    part->lastreadstatus = 1;
}

// 0x0000000140B99410
CURLcode sub_0000000140B99410(Curl_easy_140B99410* data, connectdata_140B99410* conn)
{
    HTTP_140B99410* http = (HTTP_140B99410*)g_0000000141997AF8(1, sizeof(HTTP_140B99410));
    if (!http)
        return CURLE_OUT_OF_MEMORY;

    Curl_mime_initpart(&http->form, data);
    data->http = http;

    if (data->httpwant == CURL_HTTP_VERSION_3)
    {
        if (conn->handler->flags & PROTOPT_SSL)
            conn->transport = TRNSPRT_QUIC;
        else
        {
            Curl_failf(data, "HTTP/3 requested for non-HTTPS URL");
            return CURLE_URL_MALFORMAT;
        }
    }
    return CURLE_OK;
}

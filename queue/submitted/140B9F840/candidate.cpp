// libcurl's gzip_init_writer (lib/content_encoding.c), with process_zlib_error inlined: hooks curl's allocator into the
// zlib stream and starts inflating with automatic zlib or gzip header detection.
struct Curl_easy;

typedef void* (*alloc_func)(void* opaque, unsigned int items, unsigned int size);
typedef void (*free_func)(void* opaque, void* address);

struct z_stream_s
{
    const unsigned char* next_in;    // 0x00
    unsigned int avail_in;           // 0x08
    unsigned long total_in;          // 0x0C
    unsigned char* next_out;         // 0x10
    unsigned int avail_out;          // 0x18
    unsigned long total_out;         // 0x1C
    const char* msg;                 // 0x20
    struct inflate_state* state;     // 0x28
    alloc_func zalloc;               // 0x30
    free_func zfree;                 // 0x38
    void* opaque;                    // 0x40
};

enum zlibInitState
{
    ZLIB_UNINIT,
    ZLIB_INIT,
    ZLIB_INFLATING,
    ZLIB_EXTERNAL_TRAILER,
    ZLIB_GZIP_HEADER,
    ZLIB_GZIP_INFLATING,
    ZLIB_INIT_GZIP
};

enum CURLcode
{
    CURLE_OK = 0,
    CURLE_WRITE_ERROR = 23,
    CURLE_BAD_CONTENT_ENCODING = 61
};

struct contenc_writer
{
    const void* handler;             // 0x00
    contenc_writer* downstream;      // 0x08
};

struct zlib_writer
{
    contenc_writer super;            // 0x00
    zlibInitState zlib_init;         // 0x10
    z_stream_s z;                    // 0x18
    unsigned long long trailerlen;   // 0x60
};

void sub_0000000140B9F340(void* pThis, int nA, int nB);   // 0x0000000140B9F340
void sub_0000000140B9F350(void* pUnused, void* pValue);   // 0x0000000140B9F350
int sub_0000000140BD80B0(z_stream_s* strm, int windowBits);   // 0x0000000140BD80B0
void sub_0000000140B80AC0(void* data, const char* fmt, ...);   // 0x0000000140B80AC0

#define Z_OK 0

extern "C" int __cdecl strcmp(const char* a, const char* b);
#pragma intrinsic(strcmp)

// zlib's zlibVersion, inlined by LTCG.
static inline const char* zlibVersion()
{
    return "1.2.11";
}
#define MAX_WBITS 15

static CURLcode process_zlib_error(Curl_easy* data, z_stream_s* z)
{
    if (z->msg)
        sub_0000000140B80AC0(data, "Error while processing content unencoding: %s", z->msg);
    else
        sub_0000000140B80AC0(data, "Error while processing content unencoding: Unknown failure within decompression software.");

    return CURLE_BAD_CONTENT_ENCODING;
}

// 0x0000000140B9F840
CURLcode sub_0000000140B9F840(Curl_easy* data, contenc_writer* writer)
{
    zlib_writer* zp = (zlib_writer*)writer;
    z_stream_s* z = &zp->z;

    if (!writer->downstream)
        return CURLE_WRITE_ERROR;

    z->zalloc = (alloc_func)sub_0000000140B9F340;
    z->zfree = (free_func)sub_0000000140B9F350;

    if (strcmp(zlibVersion(), "1.2.0.4") >= 0)
    {
        if (sub_0000000140BD80B0(z, MAX_WBITS + 32) != Z_OK)
            return process_zlib_error(data, z);
        zp->zlib_init = ZLIB_INIT_GZIP;
    }
    else
    {
        if (sub_0000000140BD80B0(z, -MAX_WBITS) != Z_OK)
            return process_zlib_error(data, z);
        zp->trailerlen = 8;
        zp->zlib_init = ZLIB_INIT;
    }
    return CURLE_OK;
}

// libcurl's exit_zlib (lib/content_encoding.c), with process_zlib_error inlined: frees the gzip header buffer, ends
// the inflate stream and reports its error.
struct Curl_easy;

struct z_stream_140B9F360
{
    unsigned char* next_in;     // 0x00
    unsigned int avail_in;      // 0x08
    unsigned long total_in;     // 0x0C
    unsigned char* next_out;    // 0x10
    unsigned int avail_out;     // 0x18
    unsigned long total_out;    // 0x1C
    char* msg;                  // 0x20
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
    CURLE_BAD_CONTENT_ENCODING = 61
};

// Curl_cfree and Curl_failf, under the names the verified tree gives them.
typedef void (*curl_free_callback)(void* ptr);
extern curl_free_callback gpfn_0000000141997548;   // 0x0000000141997548

int inflateEnd(z_stream_140B9F360* strm);   // 0x0000000140BD9B20
void sub_0000000140B80AC0(void* data, const char* fmt, ...);   // 0x0000000140B80AC0

#define Z_OK 0

static CURLcode process_zlib_error(Curl_easy* data, z_stream_140B9F360* z)
{
    if (z->msg)
        sub_0000000140B80AC0(data, "Error while processing content unencoding: %s", z->msg);
    else
        sub_0000000140B80AC0(data, "Error while processing content unencoding: Unknown failure within decompression software.");

    return CURLE_BAD_CONTENT_ENCODING;
}

// 0x0000000140B9F360
CURLcode exit_zlib(Curl_easy* data, z_stream_140B9F360* z, zlibInitState* zlib_init, CURLcode result)
{
    if (*zlib_init == ZLIB_GZIP_HEADER)
    {
        gpfn_0000000141997548(z->next_in);
        z->next_in = 0;
    }

    if (*zlib_init != ZLIB_UNINIT)
    {
        if (inflateEnd(z) != Z_OK && result == CURLE_OK)
            result = process_zlib_error(data, z);
        *zlib_init = ZLIB_UNINIT;
    }

    return result;
}

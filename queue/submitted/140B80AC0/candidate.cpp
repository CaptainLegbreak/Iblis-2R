// iblis: lang:c
// libcurl's Curl_failf (lib/sendf.c, 7.6x), with mvsnprintf (lib/mprintf.c) inlined.
#include <string.h>
#include <stddef.h>
#include <stdarg.h>

#define CURL_ERROR_SIZE 256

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

struct Curl_easy
{
    char aUnknown000[0x1E8];
    char* errorbuffer;                  /* 0x1E8 set.errorbuffer */
    char aUnknown1F0[0xAE1 - 0x1F0];
    unsigned char verbose;              /* 0xAE1 set.verbose */
    char aUnknownAE2[0x1273 - 0xAE2];
    unsigned char errorbuf;             /* 0x1273 state.errorbuf */
};

int Curl_debug(struct Curl_easy* data, curl_infotype type, char* ptr, size_t size);   // 0x0000000140B81200

/* mprintf.c's struct nsprintf */
struct sub_0000000140B966A0_Buffer
{
    char* pWrite;                                    /* +0x00 buffer */
    unsigned long long nCount;                       /* +0x08 length */
    unsigned long long nCapacity;                    /* +0x10 max */
};

int sub_0000000140B966A0(char c, struct sub_0000000140B966A0_Buffer* infop);   // 0x0000000140B966A0
int sub_0000000140B95C70(struct sub_0000000140B966A0_Buffer* data, int (*stream)(char, struct sub_0000000140B966A0_Buffer*), const char* format, va_list ap_save);   // 0x0000000140B95C70
// iblis: differs the formatter's first argument is an opaque output sink: a FILE* for the fputc caller, a bounded buffer here

static __inline int curl_mvsnprintf(char* buffer, size_t maxlength, const char* format, va_list ap_save)
{
    int retcode;
    struct sub_0000000140B966A0_Buffer info;

    info.pWrite = buffer;
    info.nCount = 0;
    info.nCapacity = maxlength;

    retcode = sub_0000000140B95C70(&info, sub_0000000140B966A0, format, ap_save);
    if ((retcode != -1) && info.nCapacity) {
        /* we terminate this with a zero byte */
        if (info.nCapacity == info.nCount)
            /* we're at maximum, scrap the last letter */
            info.pWrite[-1] = 0;
        else
            info.pWrite[0] = 0;
    }
    return retcode;
}

/* Curl_failf() is for messages stating why we failed. The message SHALL NOT include any LF or CR. */
// 0x0000000140B80AC0
void Curl_failf(struct Curl_easy* data, const char* fmt, ...)
{
    if (data->verbose || data->errorbuffer) {
        va_list ap;
        size_t len;
        char error[CURL_ERROR_SIZE + 2];
        va_start(ap, fmt);

        curl_mvsnprintf(error, CURL_ERROR_SIZE, fmt, ap);
        len = strlen(error);

        if (data->errorbuffer && !data->errorbuf) {
            strcpy(data->errorbuffer, error);
            data->errorbuf = 1; /* wrote error string */
        }
        error[len++] = '\n';
        Curl_debug(data, CURLINFO_TEXT, error, len);
        va_end(ap);
    }
}

// libcurl's Curl_strerror (lib/strerror.c, Windows build), with the buffer length (256) propagated by LTCG.
#include <errno.h>
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);

char* sub_000000014156F6E4(const char* pText, int nChar);   // 0x000000014156F6E4
#define curl_strrchr sub_000000014156F6E4

void* sub_0000000141588A38();   // 0x0000000141588A38
#define sys_nerr (*(int*)sub_0000000141588A38())

int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0
#define msnprintf sub_0000000140B966C0

char* get_winapi_error(int err, char* buf, unsigned long long buflen);   // 0x0000000140B7B200
const char* sub_0000000140B7AE20(int err, char* buf);   // 0x0000000140B7AE20
// iblis: differs get_winsock_error: LTCG propagated its constant length, so the call passes two arguments
#define get_winsock_error(err, buf, len) sub_0000000140B7AE20((err), (buf))

// 0x0000000140B7B2D0
const char* sub_0000000140B7B2D0(int err, char* buf)
{
    unsigned long old_win_err = GetLastError();
    int old_errno = errno;
    char* p;
    const unsigned long long buflen = 256;
    unsigned long long max;

    max = buflen - 1;
    *buf = '\0';

    if (err >= 0 && err < sys_nerr)
        strncpy(buf, strerror(err), max);
    else
    {
        if (!get_winsock_error(err, buf, max) && !get_winapi_error(err, buf, max))
            msnprintf(buf, max, "Unknown error %d (%#x)", err, err);
    }

    buf[max] = '\0';

    p = curl_strrchr(buf, '\n');
    if (p && (p - buf) >= 2)
        *p = '\0';
    p = curl_strrchr(buf, '\r');
    if (p && (p - buf) >= 1)
        *p = '\0';

    if (errno != old_errno)
        errno = old_errno;

    if (old_win_err != GetLastError())
        SetLastError(old_win_err);

    return buf;
}

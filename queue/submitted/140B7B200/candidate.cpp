// curl's get_winapi_error (lib/strerror.c): the text Windows has for an error code, without its line break.
#include <stddef.h>
extern "C" __declspec(dllimport) unsigned int __stdcall FormatMessageW(unsigned int dwFlags, const void* lpSource, unsigned int dwMessageId, unsigned int dwLanguageId, wchar_t* lpBuffer, unsigned int nSize, char** Arguments);
size_t sub_0000000141588A08(char* p1, const wchar_t* p2, size_t p3);   // 0x0000000141588A08
// iblis: differs its result is used here: the count wcstombs returns
char* sub_000000014156F468(char* pString, int nCharacter);   // 0x000000014156F468

// 0x0000000140B7B200
char* get_winapi_error(int err, char* buf, size_t buflen)
{
    wchar_t wbuf[256];
    *buf = '\0';
    wbuf[0] = L'\0';
    if (FormatMessageW(0x1200, nullptr, err, 0, wbuf, 256, nullptr))
    {
        size_t written = sub_0000000141588A08(buf, wbuf, buflen - 1);
        if (written != (size_t)-1)
            buf[written] = '\0';
        else
            *buf = '\0';
    }

    char* p = sub_000000014156F468(buf, '\n');
    if (p)
    {
        if (p > buf && *(p - 1) == '\r')
            *(p - 1) = '\0';
        else
            *p = '\0';
    }
    return *buf ? buf : nullptr;
}

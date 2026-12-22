// libcurl lib/base64.c: Curl_base64_decode and its inlined decodeQuantum. Decodes a padded base64 string into a new
// zero-terminated buffer from curl's allocator. Returns CURLE_OK (0), CURLE_OUT_OF_MEMORY (27) or
// CURLE_BAD_CONTENT_ENCODING (61).
typedef void* (*CurlMallocFunc)(unsigned long long nSize);
typedef void (*CurlFreeFunc)(void* pMemory);
extern CurlMallocFunc gpfn_0000000141998558;   // 0x0000000141998558
extern CurlFreeFunc gpfn_0000000141997548;   // 0x0000000141997548

typedef unsigned long long size_t;
extern "C" size_t __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

static const char base64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static size_t decodeQuantum(unsigned char* dest, const char* src)
{
    size_t padding = 0;
    const char* s;
    const char* p;
    unsigned long i, x = 0;

    for (i = 0, s = src; i < 4; i++, s++)
    {
        if (*s == '=')
        {
            x = (x << 6);
            padding++;
        }
        else
        {
            unsigned long v = 0;
            p = base64;

            while (*p && (*p != *s))
            {
                v++;
                p++;
            }

            if (*p == *s)
                x = (x << 6) + v;
            else
                return 0;
        }
    }

    if (padding < 1)
        dest[2] = (unsigned char)(x & 0xFFUL);

    x >>= 8;
    if (padding < 2)
        dest[1] = (unsigned char)(x & 0xFFUL);

    x >>= 8;
    dest[0] = (unsigned char)(x & 0xFFUL);

    return 3 - padding;
}

// 0x0000000140BAC1F0
int sub_0000000140BAC1F0(const char* src, unsigned char** __restrict outptr, size_t* outlen)
{
    size_t srclen = 0;
    size_t length = 0;
    size_t padding = 0;
    size_t i;
    size_t numQuantums;
    size_t rawlen = 0;
    unsigned char* pos;
    unsigned char* newstr;

    *outptr = 0;
    *outlen = 0;
    srclen = strlen(src);

    if (!srclen || srclen % 4)
        return 61;

    while ((src[length] != '=') && src[length])
        length++;

    if (src[length] == '=')
    {
        padding++;
        if (src[length + 1] == '=')
            padding++;
    }

    if (length + padding != srclen)
        return 61;

    numQuantums = srclen / 4;
    rawlen = (numQuantums * 3) - padding;

    newstr = (unsigned char*)gpfn_0000000141998558(rawlen + 1);
    if (!newstr)
        return 27;

    pos = newstr;

    for (i = 0; i < numQuantums; i++)
    {
        size_t result = decodeQuantum(pos, src);
        if (!result)
        {
            gpfn_0000000141997548(newstr);
            return 61;
        }

        pos += result;
        src += 4;
    }

    *pos = '\0';
    *outlen = rawlen;
    *outptr = newstr;
    return 0;
}

// Parses an IPv6 address in text form into 16 bytes, accepting "::" compression and a
// trailing dotted IPv4 part. Returns 1 on success, 0 on a malformed address.

#include <string.h>

int sub_00000001407AB1C0(const char* text, unsigned int* result);

// 0x00000001407AB260
int sub_00000001407AB260(const char* src, unsigned char* dst)
{
    unsigned char tmp[16];
    memset(tmp, 0, sizeof(tmp));
    unsigned char* tp = tmp;
    unsigned char* endp = tmp + 16;
    unsigned char* colonp = 0;

    if (*src == ':')
    {
        if (*++src != ':')
            return 0;
    }
    const char* curtok = src;
    int nDigits = 0;
    int bSawDigit = 0;
    unsigned int nValue = 0;
    for (;;)
    {
        int ch = *src++;
        if ((unsigned int)(ch - 'a') <= 25)
            ch -= 0x20;
        if (ch == 0)
            break;
        if ((unsigned int)(ch - '0') <= 9 || (unsigned int)(ch - 'A') <= 5)
        {
            if (nDigits >= 4)
                return 0;
            ch -= (ch > '9') ? 0x37 : 0x30;
            nValue = (nValue << 4) | ch;
            if (nValue > 0xFFFF)
                return 0;
            bSawDigit = 1;
            ++nDigits;
            continue;
        }
        if (ch == ':')
        {
            curtok = src;
            if (!bSawDigit)
            {
                if (colonp)
                    return 0;
                colonp = tp;
                continue;
            }
            if (*src == 0)
                return 0;
            if (tp + 2 > endp)
                return 0;
            *tp++ = (unsigned char)(nValue >> 8);
            *tp++ = (unsigned char)nValue;
            nDigits = 0;
            bSawDigit = 0;
            nValue = 0;
            continue;
        }
        if (ch == '.' && tp + 4 <= endp && sub_00000001407AB1C0(curtok, (unsigned int*)tp) > 0)
        {
            tp += 4;
            bSawDigit = 0;
            break;
        }
        return 0;
    }
    if (bSawDigit)
    {
        if (tp + 2 > endp)
            return 0;
        *tp++ = (unsigned char)(nValue >> 8);
        *tp++ = (unsigned char)nValue;
    }
    if (colonp)
    {
        const ptrdiff_t n = tp - colonp;
        for (ptrdiff_t i = 1; i <= n; i++)
        {
            endp[-i] = colonp[n - i];
            colonp[n - i] = 0;
        }
        tp = endp;
    }
    if (tp != endp)
        return 0;
    memcpy(dst, tmp, 16);
    return 1;
}

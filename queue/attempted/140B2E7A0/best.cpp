// curl's Curl_urldecode: decodes %XX escapes in a string into a new allocation, optionally rejecting control
// characters or zero bytes, and returns its length.
typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
extern const unsigned char g_00000001415C29E0[];   // 0x00000001415C29E0
long sub_00000001414F3AE8(const char* pString, char** ppEnd, int nBase);   // 0x00000001414F3AE8

extern "C" unsigned long long strlen(const char* s);
#pragma intrinsic(strlen)

inline int IsXDigit_140B2E7A0(unsigned char c)
{
    if (c >= 0x80)
        return 0;
    return g_00000001415C29E0[c] & 0x44;
}

inline unsigned char UlToUc_140B2E7A0(unsigned long nValue)
{
    return (unsigned char)(nValue & 0xFF);
}

enum UrlReject_140B2E7A0
{
    REJECT_NADA = 2,
    REJECT_CTRL,
    REJECT_ZERO
};

struct Curl_easy;

// 0x0000000140B2E7A0
int sub_0000000140B2E7A0(Curl_easy* data, const char* string, unsigned long long length, char** ostring, unsigned long long* olen, UrlReject_140B2E7A0 ctrl)
{
    unsigned long long alloc;
    char* ns;
    unsigned long long strindex = 0;
    unsigned long hex;
    char hexstr[3];
    char* ptr;

    alloc = (length ? length : strlen(string)) + 1;
    ns = (char*)gpfn_00000001418A8548(alloc);

    if (!ns)
        return 27;

    while (--alloc > 0)
    {
        unsigned char in = *string;
        if (('%' == in) && (alloc > 2) && IsXDigit_140B2E7A0(string[1]) && IsXDigit_140B2E7A0(string[2]))
        {
            hexstr[0] = string[1];
            hexstr[1] = string[2];
            hexstr[2] = 0;

            hex = sub_00000001414F3AE8(hexstr, &ptr, 16);

            in = UlToUc_140B2E7A0(hex);

            string += 2;
            alloc -= 2;
        }

        if (((ctrl == REJECT_CTRL) && (in < 0x20)) || ((ctrl == REJECT_ZERO) && (in == 0)))
        {
            gpfn_00000001418A86E8(ns);
            return 3;
        }

        ns[strindex++] = in;
        string++;
    }
    ns[strindex] = 0;

    if (olen)
        *olen = strindex;

    *ostring = ns;

    return 0;
}

// curl's Curl_urldecode: decodes %XX escapes in a string into a new allocation, optionally rejecting control
// characters or zero bytes, and returns its length.
typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
extern const unsigned char g_00000001416A8950[];   // 0x00000001416A8950
long sub_0000000141582208(const char* pString, char** ppEnd, int nBase);   // 0x0000000141582208

extern "C" unsigned long long strlen(const char* s);
#pragma intrinsic(strlen)

inline int IsXDigit_140BA8710(unsigned char c)
{
    if (c >= 0x80)
        return 0;
    return g_00000001416A8950[c] & 0x44;
}

inline unsigned char UlToUc_140BA8710(unsigned long nValue)
{
    return (unsigned char)(nValue & 0xFF);
}

enum UrlReject_140BA8710
{
    REJECT_NADA = 2,
    REJECT_CTRL,
    REJECT_ZERO
};

struct Curl_easy;

// 0x0000000140BA8710
int sub_0000000140BA8710(Curl_easy* data, const char* string, unsigned long long length, char** ostring, unsigned long long* olen, UrlReject_140BA8710 ctrl)
{
    unsigned long long alloc;
    char* ns;
    unsigned long long strindex = 0;
    unsigned long hex;
    char hexstr[3];
    char* ptr;

    alloc = (length ? length : strlen(string)) + 1;
    ns = (char*)gpfn_0000000141998558(alloc);

    if (!ns)
        return 27;

    while (--alloc > 0)
    {
        unsigned char in = *string;
        if (('%' == in) && (alloc > 2) && IsXDigit_140BA8710(string[1]) && IsXDigit_140BA8710(string[2]))
        {
            hexstr[0] = string[1];
            hexstr[1] = string[2];
            hexstr[2] = 0;

            hex = sub_0000000141582208(hexstr, &ptr, 16);

            in = UlToUc_140BA8710(hex);

            string += 2;
            alloc -= 2;
        }

        if (((ctrl == REJECT_CTRL) && (in < 0x20)) || ((ctrl == REJECT_ZERO) && (in == 0)))
        {
            gpfn_0000000141997548(ns);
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

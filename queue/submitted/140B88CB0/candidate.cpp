// curl's Curl_parse_login_details: splits "user:password;options" (within the first len bytes) into newly allocated
// strings, replacing the old ones.
typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
typedef void (*FreeFunc)(void* p);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
char* sub_000000014156F468(char* pString, int nCharacter);   // 0x000000014156F468
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(memcpy, strlen)

#define CURLE_OK 0
#define CURLE_OUT_OF_MEMORY 27
#define CURLE_BAD_FUNCTION_ARGUMENT 43
#define CURL_MAX_INPUT_LENGTH 8000000

// 0x0000000140B88CB0
int sub_0000000140B88CB0(const char* login, const unsigned long long len, char** userp, char** passwdp, char** optionsp)
{
    int result = CURLE_OK;
    char* ubuf = 0;
    char* pbuf = 0;
    char* obuf = 0;
    const char* psep = 0;
    const char* osep = 0;
    unsigned long long ulen;
    unsigned long long plen;
    unsigned long long olen;

    unsigned long long llen = strlen(login);
    if (llen > CURL_MAX_INPUT_LENGTH)
        return CURLE_BAD_FUNCTION_ARGUMENT;

    if (passwdp)
    {
        psep = sub_000000014156F468((char*)login, ':');
        if (psep >= login + len)
            psep = 0;
    }

    if (optionsp)
    {
        osep = sub_000000014156F468((char*)login, ';');
        if (osep >= login + len)
            osep = 0;
    }

    ulen = (psep ? (unsigned long long)(osep && psep > osep ? osep - login : psep - login)
                 : (osep ? (unsigned long long)(osep - login) : len));
    plen = (psep ? (osep && osep > psep ? (unsigned long long)(osep - psep) : (unsigned long long)(login + len - psep)) - 1 : 0);
    olen = (osep ? (psep && psep > osep ? (unsigned long long)(psep - osep) : (unsigned long long)(login + len - osep)) - 1 : 0);

    if (userp && ulen)
    {
        ubuf = (char*)gpfn_0000000141998558(ulen + 1);
        if (!ubuf)
            result = CURLE_OUT_OF_MEMORY;
    }

    if (!result && passwdp && plen)
    {
        pbuf = (char*)gpfn_0000000141998558(plen + 1);
        if (!pbuf)
        {
            gpfn_0000000141997548(ubuf);
            result = CURLE_OUT_OF_MEMORY;
        }
    }

    if (!result && optionsp && olen)
    {
        obuf = (char*)gpfn_0000000141998558(olen + 1);
        if (!obuf)
        {
            gpfn_0000000141997548(pbuf);
            gpfn_0000000141997548(ubuf);
            result = CURLE_OUT_OF_MEMORY;
        }
    }

    if (!result)
    {
        if (ubuf)
        {
            memcpy(ubuf, login, ulen);
            ubuf[ulen] = '\0';
            gpfn_0000000141997548(*userp);
            *userp = 0;
            *userp = ubuf;
        }
        if (pbuf)
        {
            memcpy(pbuf, psep + 1, plen);
            pbuf[plen] = '\0';
            gpfn_0000000141997548(*passwdp);
            *passwdp = 0;
            *passwdp = pbuf;
        }
        if (obuf)
        {
            memcpy(obuf, osep + 1, olen);
            obuf[olen] = '\0';
            gpfn_0000000141997548(*optionsp);
            *optionsp = 0;
            *optionsp = obuf;
        }
    }

    return result;
}

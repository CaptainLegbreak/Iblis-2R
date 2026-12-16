extern "C" unsigned long long strlen(const char* szString);
#pragma intrinsic(strlen)

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938

// Replaces a stored string with a copy of szValue: 0, 43 (too long) or 27 (out of memory). libcurl's Curl_setstropt.
// 0x0000000140B7BB30
int sub_0000000140B7BB30(char** pString, const char* szValue)
{
    gpfn_0000000141997548(*pString);
    *pString = nullptr;

    if (szValue)
    {
        char* szCopy = gpfn_0000000141997938(szValue);
        if (szCopy)
        {
            unsigned long long nLength = strlen(szCopy);
            if (nLength > 8000000)
            {
                gpfn_0000000141997548(szCopy);
                return 43;
            }
        }
        if (!szCopy)
        {
            return 27;
        }
        *pString = szCopy;
    }
    return 0;
}

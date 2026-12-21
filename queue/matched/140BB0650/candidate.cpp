#include <cstring>

typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938

struct Handle_140BB0650
{
    char pad00[0x70];
    char* szValue;                          // 0x70
};

// Replaces the handle's string with a copy of szValue (or clears it): 43 without a handle, 27 when out of memory.
inline int SetString_140BB0650(Handle_140BB0650* pHandle, const char* szValue)
{
    if (!pHandle)
        return 43;
    gpfn_0000000141997548(pHandle->szValue);
    pHandle->szValue = nullptr;
    if (szValue)
    {
        pHandle->szValue = gpfn_0000000141997938(szValue);
        if (!pHandle->szValue)
            return 27;
    }
    return 0;
}

// Sets the handle's string from nLength bytes at pValue (not terminated), or from pValue itself when either is
// empty.
// 0x0000000140BB0650
int sub_0000000140BB0650(Handle_140BB0650* pHandle, const char* pValue, unsigned long long nLength)
{
    if (pValue && nLength)
    {
        char* szCopy = (char*)gpfn_0000000141998558(nLength + 1);
        if (!szCopy)
            return 27;
        memcpy(szCopy, pValue, nLength);
        szCopy[nLength] = 0;
        int nResult = SetString_140BB0650(pHandle, szCopy);
        gpfn_0000000141997548(szCopy);
        return nResult;
    }
    return SetString_140BB0650(pHandle, pValue);
}

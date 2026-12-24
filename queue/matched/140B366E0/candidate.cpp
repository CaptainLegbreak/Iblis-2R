#include <cstring>

typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8

struct Handle_140B366E0
{
    char pad00[0x70];
    char* szValue;                          // 0x70
};

// Replaces the handle's string with a copy of szValue (or clears it): 43 without a handle, 27 when out of memory.
inline int SetString_140B366E0(Handle_140B366E0* pHandle, const char* szValue)
{
    if (!pHandle)
        return 43;
    gpfn_00000001418A86E8(pHandle->szValue);
    pHandle->szValue = nullptr;
    if (szValue)
    {
        pHandle->szValue = gpfn_00000001418A8DF8(szValue);
        if (!pHandle->szValue)
            return 27;
    }
    return 0;
}

// Sets the handle's string from nLength bytes at pValue (not terminated), or from pValue itself when either is
// empty.
// 0x0000000140B366E0
int sub_0000000140B366E0(Handle_140B366E0* pHandle, const char* pValue, unsigned long long nLength)
{
    if (pValue && nLength)
    {
        char* szCopy = (char*)gpfn_00000001418A8548(nLength + 1);
        if (!szCopy)
            return 27;
        memcpy(szCopy, pValue, nLength);
        szCopy[nLength] = 0;
        int nResult = SetString_140B366E0(pHandle, szCopy);
        gpfn_00000001418A86E8(szCopy);
        return nResult;
    }
    return SetString_140B366E0(pHandle, pValue);
}

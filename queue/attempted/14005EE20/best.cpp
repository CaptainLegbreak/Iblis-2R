extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct String_14005CEA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014005CEA0(String_14005CEA0* pString, unsigned long long nRequired);   // 0x000000014005CEA0

// Inserts nCount characters at nPos, growing the storage first. The source may lie inside the string's own buffer:
// then it is read from where it sits once the tail has moved.
// 0x000000014005EE20
String_14005CEA0* sub_000000014005EE20(String_14005CEA0* pString, unsigned long long nPos, const char* pSource, unsigned long long nCount)
{
    const unsigned long long nNewSize = pString->nSize + nCount;
    const unsigned long long nSourceOffset = pSource - pString->pData;
    sub_000000014005CEA0(pString, nNewSize);
    char* pInsert = pString->pData + nPos;
    if (pString->nSize - nPos)
        memmove(pInsert + nCount, pInsert, pString->nSize - nPos);
    if (nCount)
    {
        if (nSourceOffset < pString->nSize)
            memmove(pInsert, pString->pData + (nSourceOffset < nPos ? nSourceOffset : nSourceOffset + nCount), nCount);
        else
            memcpy(pInsert, pSource, nCount);
    }
    pString->pData[nNewSize] = 0;
    pString->nSize = nNewSize;
    return pString;
}

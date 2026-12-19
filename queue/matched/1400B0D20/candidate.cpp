// Replaces part of a string with other text, which may itself lie inside the string.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
// The runtime copy routine, reached under a second name for copies that may overlap (the runtime one moves safely).
namespace Overlap_1400B0D20
{
void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
}

struct String_1400B0D20
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014005CEC0(String_1400B0D20* pString, unsigned long long nRequired);   // 0x000000014005CEC0
// iblis: differs this caller names the string type locally

// 0x00000001400B0D20
String_1400B0D20* sub_00000001400B0D20(String_1400B0D20* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc)
{
    unsigned long long nSrcOffset = pSrc - pThis->pData;
    unsigned long long nErase = pThis->nSize - nPos;
    if (nCount < nErase)
        nErase = nCount;
    unsigned long long nNewSize = pThis->nSize - nErase + nSrc;
    sub_000000014005CEC0(pThis, nNewSize);
    char* pDest = pThis->pData + nPos;
    char* pTail = pDest + nErase;
    char* pTailDest = pDest + nSrc;
    if (nSrcOffset < pThis->nSize)
    {
        if (nNewSize <= pThis->nSize && nSrc)
            Overlap_1400B0D20::memcpy(pDest, pThis->pData + nSrcOffset, nSrc);
        unsigned long long nTail = pThis->nSize - nErase - nPos;
        if (nTail)
            memcpy(pTailDest, pTail, nTail);
        if (nNewSize > pThis->nSize)
        {
            if (nSrcOffset >= nPos)
                nSrcOffset += nSrc - nCount;
            if (nSrc)
                Overlap_1400B0D20::memcpy(pDest, pThis->pData + nSrcOffset, nSrc);
        }
    }
    else
    {
        unsigned long long nTail = pThis->nSize - nErase - nPos;
        if (nTail)
            memcpy(pTailDest, pTail, nTail);
        if (nSrc)
            memcpy(pDest, pSrc, nSrc);
    }
    pThis->pData[nNewSize] = 0;
    pThis->nSize = nNewSize;
    return pThis;
}

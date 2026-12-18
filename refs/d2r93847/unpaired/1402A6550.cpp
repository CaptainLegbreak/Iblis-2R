// Copies [pFirst, pLast) to pDest with memcpy (memmove semantics in the UCRT) and returns pLast.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001412D3660

// 0x00000001402A6550
char* sub_00000001402A6550(void* pThis, char* pFirst, char* pLast, void* pUnused, char* pDest)
{
    memcpy(pDest, pFirst, pLast - pFirst);
    return pLast;
}

// Copies nSize bytes from pSource to pDest with memcpy and returns pDest.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001412D3660

// 0x000000014121B9E0
void* sub_000000014121B9E0(void* pDest, void* pUnused1, const void* pSource, void* pUnused2, unsigned int nSize)
{
    memcpy(pDest, pSource, nSize);
    return pDest;
}

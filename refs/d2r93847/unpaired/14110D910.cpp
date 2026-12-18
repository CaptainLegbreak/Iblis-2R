// Copies nCount wide characters from pSource to pDest (when nCount is positive); returns pDest.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001412D3660

// 0x000000014110D910
wchar_t* sub_000000014110D910(wchar_t* pDest, const wchar_t* pSource, int nCount)
{
    if (nCount > 0)
    {
        memcpy(pDest, pSource, nCount * sizeof(wchar_t));
    }

    return pDest;
}

// Copies (memcpy) and reports success.

typedef unsigned long long size_t;

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001412D3660

// 0x0000000141A60050
bool sub_0000000141A60050(void* pDest, const void* pSrc, size_t nSize)
{
    memcpy(pDest, pSrc, nSize);
    return true;
}

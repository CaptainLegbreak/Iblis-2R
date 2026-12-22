extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

template <int N> inline void CopyBytes_140F0AAD0(void* pDst, const void* pSrc)
{
    memcpy(pDst, pSrc, N);
}

// Copies a value of 1, 2, 3, 4, 6, 8, 12 or 16 bytes; other sizes copy nothing.
// 0x0000000140F0AAD0
void sub_0000000140F0AAD0(void* __restrict pDst, const void* __restrict pSrc, unsigned int nSize)
{
    switch (nSize)
    {
    case 1:
        CopyBytes_140F0AAD0<1>(pDst, pSrc);
        break;
    case 2:
        CopyBytes_140F0AAD0<2>(pDst, pSrc);
        break;
    case 3:
        CopyBytes_140F0AAD0<3>(pDst, pSrc);
        break;
    case 4:
        CopyBytes_140F0AAD0<4>(pDst, pSrc);
        break;
    case 6:
        CopyBytes_140F0AAD0<6>(pDst, pSrc);
        break;
    case 8:
        CopyBytes_140F0AAD0<8>(pDst, pSrc);
        break;
    case 12:
        CopyBytes_140F0AAD0<12>(pDst, pSrc);
        break;
    case 16:
        CopyBytes_140F0AAD0<16>(pDst, pSrc);
        break;
    }
}

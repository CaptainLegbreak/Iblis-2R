// Zero-fills a block with rep stosb.

typedef unsigned long long size_t;
extern "C" void __stosb(unsigned char* pDest, unsigned char nData, size_t nCount);
#pragma intrinsic(__stosb)

// 0x0000000141BCACC0
void sub_0000000141BCACC0(void* pDest, size_t nCount)
{
    __stosb(static_cast<unsigned char*>(pDest), 0, nCount);
}

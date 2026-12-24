// 0x0000000140920960  allocate a constant block and fill it with the two parameter sets, each 16-byte aligned
#include <xmmintrin.h>

struct Block_140890160
{
    void* pOwner;                           // 0x00
    char* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
};

struct Allocator_140890160
{
    Block_140890160 sub_0000000140890160(unsigned int nSize, unsigned int nAlignment);   // 0x0000000140890160
};

struct ParamsA_140920960
{
    __m128 a[14];
};

struct ParamsB_140920960
{
    __m128 a[26];
};

template <class T>
static __forceinline T* Place_140920960(char*& pCursor)
{
    T* p = (T*)(((unsigned long long)pCursor + 15) & ~15ull);
    pCursor = (char*)(p + 1);
    return p;
}

// 0x0000000140920960
Block_140890160 sub_0000000140920960(Allocator_140890160* pAllocator, const ParamsA_140920960* pA, const ParamsB_140920960* pB)
{
    Block_140890160 tBlock = pAllocator->sub_0000000140890160(0x280, 0x100);
    char* pCursor = tBlock.pData;
    *Place_140920960<ParamsA_140920960>(pCursor) = *pA;
    *Place_140920960<ParamsB_140920960>(pCursor) = *pB;
    return tBlock;
}

// 0x0000000140993530  allocate a constant block and fill it with the two parameter sets, each 16-byte aligned
#include <xmmintrin.h>

struct Block_140901700
{
    void* pOwner;                           // 0x00
    char* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
};

struct Allocator_140901700
{
    Block_140901700 sub_0000000140901700(unsigned int nSize, unsigned int nAlignment);   // 0x0000000140901700
};

struct ParamsA_140993530
{
    __m128 a[14];
};

struct ParamsB_140993530
{
    __m128 a[26];
};

template <class T>
static __forceinline T* Place_140993530(char*& pCursor)
{
    T* p = (T*)(((unsigned long long)pCursor + 15) & ~15ull);
    pCursor = (char*)(p + 1);
    return p;
}

// 0x0000000140993530
Block_140901700 sub_0000000140993530(Allocator_140901700* pAllocator, const ParamsA_140993530* pA, const ParamsB_140993530* pB)
{
    Block_140901700 tBlock = pAllocator->sub_0000000140901700(0x280, 0x100);
    char* pCursor = tBlock.pData;
    *Place_140993530<ParamsA_140993530>(pCursor) = *pA;
    *Place_140993530<ParamsB_140993530>(pCursor) = *pB;
    return tBlock;
}

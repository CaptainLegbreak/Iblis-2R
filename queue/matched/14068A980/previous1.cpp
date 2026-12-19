typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nCount);

struct Pair_14068A980
{
    long long a;
    long long b;
};

struct Block_14068A980
{
    long long n00;                          // 0x00
    Pair_14068A980 t08;                     // 0x08
    char pad18[0x88];
};

#pragma pack(push, 4)
struct Target_14068A980
{
    char pad00[0xB4];
    Block_14068A980 tBlock;                 // 0xB4
};
#pragma pack(pop)

struct Object_14068A980
{
    char pad000[0x7D8];
    unsigned char aFlags[0x10];             // 0x7D8
    int nFlags;                             // 0x7E8
    char pad7EC[0x0C];
    Target_14068A980* pTarget;              // 0x7F8
    Block_14068A980 tBlock;                 // 0x800
    char pad8A0[0x938 - 0x8A0];
    Pair_14068A980 t938;                    // 0x938
};

// Sets every flag, then publishes the block (with 0x938 copied into it) to the target.
// 0x14068A980
void sub_000000014068A980(Object_14068A980* pThis)
{
    if (pThis->nFlags > 0)
        memset(pThis->aFlags, 1, pThis->nFlags);
    pThis->tBlock.t08 = pThis->t938;
    pThis->pTarget->tBlock = pThis->tBlock;
}

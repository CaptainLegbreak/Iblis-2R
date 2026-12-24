#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B17C8[];   // 0x00000001416B17C8

struct Block_14047E700
{
    char aData[0x418];

    Block_14047E700(const Block_14047E700& other);   // 0x000000014047E700
};
typedef unsigned long long size_t;

struct Bound_140CC61F0
{
    Block_14047E700 tBlock;                 // 0x000
    char bFirst;                            // 0x418
    char bSecond;                           // 0x419
};
struct Callable_140CC61F0
{
    void** pVtbl;                           // 0x00
    char bId;                               // 0x08
    char unk0x09[7];
    Bound_140CC61F0 tBound;                 // 0x10
};

__forceinline void CopyBound_140CC61F0(Bound_140CC61F0* pTo, const Bound_140CC61F0* pFrom)
{
    new (&pTo->tBlock) Block_14047E700(pFrom->tBlock);
    pTo->bFirst = pFrom->bFirst;
    pTo->bSecond = pFrom->bSecond;
}

// Copies the callable into pWhere: the id byte, then the bound block and two flag bytes.
// 0x0000000140CC61F0
Callable_140CC61F0* sub_0000000140CC61F0(const Callable_140CC61F0* pThis, Callable_140CC61F0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bId = pThis->bId;
    CopyBound_140CC61F0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416B17C8;
    return pWhere;
}

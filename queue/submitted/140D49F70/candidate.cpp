extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179ED88[];   // 0x000000014179ED88

struct Block_1404CAB30
{
    char aData[0x418];

    Block_1404CAB30(const Block_1404CAB30& other);   // 0x00000001404CAB30
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Bound_140D49F70
{
    Block_1404CAB30 tBlock;                 // 0x000
    char bFirst;                            // 0x418
    char bSecond;                           // 0x419
};
struct Callable_140D49F70
{
    void** pVtbl;                           // 0x00
    char bId;                               // 0x08
    char unk0x09[7];
    Bound_140D49F70 tBound;                 // 0x10
};

__forceinline void CopyBound_140D49F70(Bound_140D49F70* pTo, const Bound_140D49F70* pFrom)
{
    new (&pTo->tBlock) Block_1404CAB30(pFrom->tBlock);
    pTo->bFirst = pFrom->bFirst;
    pTo->bSecond = pFrom->bSecond;
}

// Copies the callable into pWhere: the id byte, then the bound block and two flag bytes.
// 0x0000000140D49F70
Callable_140D49F70* sub_0000000140D49F70(const Callable_140D49F70* pThis, Callable_140D49F70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bId = pThis->bId;
    CopyBound_140D49F70(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_000000014179ED88;
    return pWhere;
}

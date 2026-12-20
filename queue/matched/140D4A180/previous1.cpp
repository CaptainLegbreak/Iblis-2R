extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179ED88[];   // 0x000000014179ED88

struct Block_1404CB8E0
{
    char aData[0x418];

    Block_1404CB8E0(const Block_1404CB8E0& other);   // 0x00000001404CB8E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Bound_140D4A180
{
    Block_1404CB8E0 tBlock;                 // 0x000
    char bFirst;                            // 0x418
    char bSecond;                           // 0x419
};
struct Source140D4A180
{
    char bId;                               // 0x00
    char unk0x01[7];
    Bound_140D4A180 tBound;                 // 0x08
};
struct Event140D4A180
{
    void** pVTable;                         // 0x00
    char bId;                               // 0x08
    char unk0x09[7];
    Bound_140D4A180 tBound;                 // 0x10
};

__forceinline void CopyBound_140D4A180(Bound_140D4A180* pTo, const Bound_140D4A180* pFrom)
{
    new (&pTo->tBlock) Block_1404CB8E0(pFrom->tBlock);
    pTo->bFirst = pFrom->bFirst;
    pTo->bSecond = pFrom->bSecond;
}

// Constructor from the message: copies the id byte, then the bound block and two flag bytes, then sets the final vtable.
// 0x0000000140D4A180
Event140D4A180* sub_0000000140D4A180(Event140D4A180* pEvent, const Source140D4A180* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    pEvent->bId = pSource->bId;
    CopyBound_140D4A180(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_000000014179ED88;
    return pEvent;
}

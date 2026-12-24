#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B17C8[];   // 0x00000001416B17C8

struct Block_14047F4B0
{
    char aData[0x418];

    Block_14047F4B0(const Block_14047F4B0& other);   // 0x000000014047F4B0
};
typedef unsigned long long size_t;

struct Bound_140CC6400
{
    Block_14047F4B0 tBlock;                 // 0x000
    char bFirst;                            // 0x418
    char bSecond;                           // 0x419
};
struct Source140D4A180
{
    char bId;                               // 0x00
    char unk0x01[7];
    Bound_140CC6400 tBound;                 // 0x08
};
struct Event140CC6400
{
    void** pVTable;                         // 0x00
    char bId;                               // 0x08
    char unk0x09[7];
    Bound_140CC6400 tBound;                 // 0x10
};

__forceinline void CopyBound_140CC6400(Bound_140CC6400* pTo, const Bound_140CC6400* pFrom)
{
    new (&pTo->tBlock) Block_14047F4B0(pFrom->tBlock);
    pTo->bFirst = pFrom->bFirst;
    pTo->bSecond = pFrom->bSecond;
}

// Constructor from the message: copies the id byte, then the bound block and two flag bytes, then sets the final vtable.
// 0x0000000140CC6400
Event140CC6400* sub_0000000140CC6400(Event140CC6400* pEvent, const Source140D4A180* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    pEvent->bId = pSource->bId;
    CopyBound_140CC6400(&pEvent->tBound, &pSource->tBound);
    pEvent->pVTable = g_00000001416B17C8;
    return pEvent;
}

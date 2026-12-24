struct ItemData_1402DE8B0
{
    char _unk0x00[0x18];
    unsigned int dwFlags;                    // +0x18
    char _unk0x1C[0x2C];
    unsigned short wValue48;                 // +0x48
    char _unk0x4A[0x4];
    unsigned short wValue4E;                 // +0x4E
};
struct Unit
{
    int type;                                // +0x00
    char pad4[0xc];
    ItemData_1402DE8B0* data;                // +0x10
};
struct D2GameStrc;
struct Context
{
    char pad[0x10];
    D2GameStrc* game;                        // +0x10
    int value;                               // +0x18
    char pad1c[0x8c];
    int nA8;                                 // +0xA8
    char padAC[0x8];
    int nB4;                                 // +0xB4
};

unsigned short sub_000000014022EFB0(Unit* item);   // 0x000000014022EFB0
unsigned short sub_000000014037F460(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD, int nE);   // 0x000000014037F460
// iblis: differs the result is used as a 16-bit value here (the caller zero-extends ax), so it is declared to return one
unsigned short sub_000000014037F0D0(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD);   // 0x000000014037F0D0
// iblis: differs the result is used as a 16-bit value here (the caller zero-extends ax), so it is declared to return one
void sub_000000014037EFC0(Unit* item, Context* context);   // 0x000000014037EFC0

// The body of 0x14037FB20, inlined here.
inline unsigned short Dispatch_14037FB20(Unit* pItem, int nA, int nB, int nC, int nD)
{
    if (sub_000000014022EFB0(pItem) >= 1)
        return sub_000000014037F460(pItem, 1, nA, nB, nC, nD, 0);
    return sub_000000014037F0D0(pItem, 1, nA, nB, nC, nD);
}

struct Holder_1402DE8B0
{
    Unit* pItem;                             // 0x00

    __forceinline ItemData_1402DE8B0* ItemData()
    {
        Unit* pUnit = pItem;
        if (pUnit && pUnit->type == 4)
            return pUnit->data;
        return nullptr;
    }
};

// Applies the context's two values to the held item, keeping each result in the item's data; returns 0 when both came back zero.
// 0x00000001402DE8B0
int sub_00000001402DE8B0(Holder_1402DE8B0* pHolder, Context* pContext)
{
    int bForce = 0;
    unsigned short wFirst = 0;
    int nFirst = pContext->nA8;
    if (nFirst < 0)
        bForce = 1;
    else
    {
        wFirst = Dispatch_14037FB20(pHolder->pItem, nFirst > 0, 1, 1, nFirst);
        if (ItemData_1402DE8B0* pData = pHolder->ItemData())
            pData->wValue48 = wFirst;
        if (!wFirst)
            bForce = 1;
    }
    if (bForce || pContext->nB4 >= 0)
    {
        int nSecond = pContext->nB4;
        if (nSecond > 0)
            bForce = 1;
        unsigned short wSecond = Dispatch_14037FB20(pHolder->pItem, bForce, 1, 0, nSecond);
        if (ItemData_1402DE8B0* pData = pHolder->ItemData())
            pData->wValue4E = wSecond;
        if (!wFirst && !wSecond)
            return 0;
    }
    Unit* pItem = pHolder->pItem;
    if (pItem && pItem->type == 4 && pItem->data)
        pItem->data->dwFlags &= ~0x10u;
    sub_000000014037EFC0(pHolder->pItem, pContext);
    return 1;
}

struct ItemData_140327DA0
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
    ItemData_140327DA0* data;                // +0x10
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

unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
unsigned short sub_00000001403CB110(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD, int nE);   // 0x00000001403CB110
// iblis: differs the result is used as a 16-bit value here (the caller zero-extends ax), so it is declared to return one
unsigned short sub_00000001403CAD80(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD);   // 0x00000001403CAD80
// iblis: differs the result is used as a 16-bit value here (the caller zero-extends ax), so it is declared to return one
void sub_00000001403CAC70(Unit* item, Context* context);   // 0x00000001403CAC70

// The body of 0x1403CB7A0, inlined here.
inline unsigned short Dispatch_1403CB7A0(Unit* pItem, int nA, int nB, int nC, int nD)
{
    if (sub_0000000140275C80(pItem) >= 1)
        return sub_00000001403CB110(pItem, 1, nA, nB, nC, nD, 0);
    return sub_00000001403CAD80(pItem, 1, nA, nB, nC, nD);
}

struct Holder_140327DA0
{
    Unit* pItem;                             // 0x00

    __forceinline ItemData_140327DA0* ItemData()
    {
        Unit* pUnit = pItem;
        if (pUnit && pUnit->type == 4)
            return pUnit->data;
        return nullptr;
    }
};

// Applies the context's two values to the held item, keeping each result in the item's data; returns 0 when both came back zero.
// 0x0000000140327DA0
int sub_0000000140327DA0(Holder_140327DA0* pHolder, Context* pContext)
{
    int bForce = 0;
    unsigned short wFirst = 0;
    int nFirst = pContext->nA8;
    if (nFirst < 0)
        bForce = 1;
    else
    {
        wFirst = Dispatch_1403CB7A0(pHolder->pItem, nFirst > 0, 1, 1, nFirst);
        if (ItemData_140327DA0* pData = pHolder->ItemData())
            pData->wValue48 = wFirst;
        if (!wFirst)
            bForce = 1;
    }
    if (bForce || pContext->nB4 >= 0)
    {
        int nSecond = pContext->nB4;
        if (nSecond > 0)
            bForce = 1;
        unsigned short wSecond = Dispatch_1403CB7A0(pHolder->pItem, bForce, 1, 0, nSecond);
        if (ItemData_140327DA0* pData = pHolder->ItemData())
            pData->wValue4E = wSecond;
        if (!wFirst && !wSecond)
            return 0;
    }
    Unit* pItem = pHolder->pItem;
    if (pItem && pItem->type == 4 && pItem->data)
        pItem->data->dwFlags &= ~0x10u;
    sub_00000001403CAC70(pHolder->pItem, pContext);
    return 1;
}

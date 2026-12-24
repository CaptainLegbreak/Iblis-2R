// Picks which of the widget's four state slots applies for the current entry: the active one when this widget is the
// entry's binding with the same flag (or the entry index already matches), else the one the state table gives for the
// flag, then for the other flag, else the fallback.
struct Widget;
struct Owner_140C85690;
Widget* sub_0000000140C85690(Owner_140C85690* pOwner);   // 0x0000000140C85690

#pragma pack(push, 1)
struct StateEntry_140C89BF0
{
    int nIndex;                     // 0x00
    unsigned short nState;          // 0x04
    int nFlag;                      // 0x06
};
#pragma pack(pop)

extern StateEntry_140C89BF0 g_00000001418FA580[138];   // 0x00000001418FA580 (ends at 0x00000001418FAAE4)

struct Holder_140C89BF0
{
    char pad000[0x190];
    bool bFlag;                     // 0x190
    char pad191[0x03];
    int nIndex;                     // 0x194
};

struct Slot_140C89BF0 { char data[0x10]; };

struct Widget_140C89BF0
{
    char pad000[0x558];
    Slot_140C89BF0 tActive;         // 0x558
    Slot_140C89BF0 tSame;           // 0x568
    Slot_140C89BF0 tOther;          // 0x578
    Slot_140C89BF0 tFallback;       // 0x588
    char pad598[0x08];
    int nIndex;                     // 0x5A0
    char pad5A4[0x04];
    Holder_140C89BF0* pHolder;      // 0x5A8
};

inline const StateEntry_140C89BF0* FindState_140C89BF0(int nIndex, bool bFlag)
{
    for (int i = 0; i < 138; ++i)
    {
        const StateEntry_140C89BF0* pEntry = &g_00000001418FA580[i];
        if (pEntry->nIndex == nIndex && pEntry->nFlag == bFlag)
            return pEntry;
    }
    return nullptr;
}

// 0x0000000140C89BF0
Slot_140C89BF0* sub_0000000140C89BF0(Widget_140C89BF0* pThis, bool bFlag)
{
    if (((void*)sub_0000000140C85690((Owner_140C85690*)pThis->pHolder) == pThis && pThis->pHolder->bFlag == bFlag)
        || pThis->pHolder->nIndex == pThis->nIndex)
        return &pThis->tActive;
    const StateEntry_140C89BF0* pEntry = FindState_140C89BF0(pThis->nIndex, bFlag);
    if (pEntry && pEntry->nState != 0xFFFF)
        return &pThis->tSame;
    pEntry = FindState_140C89BF0(pThis->nIndex, !bFlag);
    if (pEntry && pEntry->nState != 0xFFFF)
        return &pThis->tOther;
    return &pThis->tFallback;
}

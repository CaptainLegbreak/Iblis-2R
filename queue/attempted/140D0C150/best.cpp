// Picks which of the widget's four state slots applies for the current entry: the active one when this widget is the
// entry's binding with the same flag (or the entry index already matches), else the one the state table gives for the
// flag, then for the other flag, else the fallback.
struct Widget;
struct Owner_140D07B20;
Widget* sub_0000000140D07B20(Owner_140D07B20* pOwner);   // 0x0000000140D07B20

#pragma pack(push, 1)
struct StateEntry_140D0C150
{
    int nIndex;                     // 0x00
    unsigned short nState;          // 0x04
    int nFlag;                      // 0x06
};
#pragma pack(pop)

extern StateEntry_140D0C150 g_00000001419E95F0[138];   // 0x00000001419E95F0 (ends at 0x00000001419E9B54)

struct Holder_140D0C150
{
    char pad000[0x190];
    bool bFlag;                     // 0x190
    char pad191[0x03];
    int nIndex;                     // 0x194
};

struct Slot_140D0C150 { char data[0x10]; };

struct Widget_140D0C150
{
    char pad000[0x558];
    Slot_140D0C150 tActive;         // 0x558
    Slot_140D0C150 tSame;           // 0x568
    Slot_140D0C150 tOther;          // 0x578
    Slot_140D0C150 tFallback;       // 0x588
    char pad598[0x08];
    int nIndex;                     // 0x5A0
    char pad5A4[0x04];
    Holder_140D0C150* pHolder;      // 0x5A8
};

inline const StateEntry_140D0C150* FindState_140D0C150(int nIndex, bool bFlag)
{
    for (int i = 0; i < 138; ++i)
    {
        const StateEntry_140D0C150* pEntry = &g_00000001419E95F0[i];
        if (pEntry->nIndex == nIndex && pEntry->nFlag == bFlag)
            return pEntry;
    }
    return nullptr;
}

// 0x0000000140D0C150
Slot_140D0C150* sub_0000000140D0C150(Widget_140D0C150* pThis, bool bFlag)
{
    if (((void*)sub_0000000140D07B20((Owner_140D07B20*)pThis->pHolder) == pThis && pThis->pHolder->bFlag == bFlag)
        || pThis->pHolder->nIndex == pThis->nIndex)
        return &pThis->tActive;
    const StateEntry_140D0C150* pEntry = FindState_140D0C150(pThis->nIndex, bFlag);
    if (pEntry && pEntry->nState != 0xFFFF)
        return &pThis->tSame;
    pEntry = FindState_140D0C150(pThis->nIndex, !bFlag);
    if (pEntry && pEntry->nState != 0xFFFF)
        return &pThis->tOther;
    return &pThis->tFallback;
}

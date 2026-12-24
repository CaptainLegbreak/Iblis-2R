struct Item_140CB4170;

// The chosen character's place in its list; bValid tells whether there is one.
struct Selection_14047D860
{
    unsigned long long nIndex;                         // 0x00
    bool bValid;                                       // 0x08
};

extern int g_0000000141C814A4;   // 0x0000000141C814A4
extern Selection_14047D860 g_0000000141D26548;   // 0x0000000141D26548
extern Selection_14047D860 g_0000000141D26570;   // 0x0000000141D26570
extern void** g_0000000141D26558;   // 0x0000000141D26558
extern unsigned long long g_0000000141D26560;   // 0x0000000141D26560
// iblis: differs the whole count; the other units read its low half
extern void** g_0000000141D26598;   // 0x0000000141D26598
extern unsigned long long g_0000000141D265A0;   // 0x0000000141D265A0
// iblis: differs the whole count; the other units read its low half
// A place in the characters of a mode.
struct ItemRef_14047D860
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};
inline int GetList_14047D030(int nMode)
{
    if (nMode == 1)
        return 0;
    return 1;
}
inline const Selection_14047D860& GetSelection_14047D030(int nMode)
{
    if (nMode == 1)
        return g_0000000141D26548;
    return g_0000000141D26570;
}
inline unsigned long long GetCount_14047D030(int nList)
{
    return nList == 0 ? g_0000000141D26560 : g_0000000141D265A0;
}
inline void** GetData_14047D030(int nList)
{
    return nList == 0 ? g_0000000141D26558 : g_0000000141D26598;
}
inline bool IsValid_14047D030(ItemRef_14047D860 tRef)
{
    return !(GetCount_14047D030(tRef.nMode) <= tRef.nIndex);
}
inline Item_140CB4170* GetEntry_14047D030(int nMode, unsigned long long nIndex)
{
    return (Item_140CB4170*)GetData_14047D030(nMode)[nIndex];
}
inline Item_140CB4170* Find_14047D030(ItemRef_14047D860 tRef)
{
    Item_140CB4170* pResult = nullptr;
    if (IsValid_14047D030(tRef))
    {
        if (Item_140CB4170* pEntry = GetEntry_14047D030(tRef.nMode, tRef.nIndex))
            pResult = pEntry;
    }
    return pResult;
}
inline ItemRef_14047D860 MakeRef_14047D030(int nMode, const Selection_14047D860& tSelection)
{
    ItemRef_14047D860 tRef = {nMode, tSelection.nIndex};
    return tRef;
}
// The place of the mode's selected character, looked up in its list.
inline Item_140CB4170* FindSelected_14047D030()
{
    const Selection_14047D860& tSelection = GetSelection_14047D030(g_0000000141C814A4);
    if (tSelection.bValid)
    {
        ItemRef_14047D860 tRef = MakeRef_14047D030(GetList_14047D030(g_0000000141C814A4), tSelection);
        return Find_14047D030(tRef);
    }
    return nullptr;
}

// The selected character of the current mode's list, or null when none is selected. Kept in this unit, equal to its own address,
// so the compiler knows which registers it leaves alone, as link-time code generation did.
// 0x000000014047D030
static __declspec(noinline) Item_140CB4170* sub_000000014047D030(struct Owner_140CB4170*)
{
    return FindSelected_14047D030();
}

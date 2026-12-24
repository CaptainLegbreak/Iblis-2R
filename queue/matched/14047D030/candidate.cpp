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
inline int GetList(int nMode)
{
    if (nMode == 1)
        return 0;
    return 1;
}
inline const Selection_14047D860& GetSelection(int nMode)
{
    if (nMode == 1)
        return g_0000000141D26548;
    return g_0000000141D26570;
}
inline unsigned long long GetCount(int nList)
{
    return nList == 0 ? g_0000000141D26560 : g_0000000141D265A0;
}
inline void** GetData(int nList)
{
    return nList == 0 ? g_0000000141D26558 : g_0000000141D26598;
}
inline bool IsValid(ItemRef_14047D860 tRef)
{
    return !(GetCount(tRef.nMode) <= tRef.nIndex);
}
inline Item_140CB4170* GetEntry(int nMode, unsigned long long nIndex)
{
    return (Item_140CB4170*)GetData(nMode)[nIndex];
}
inline Item_140CB4170* Find(ItemRef_14047D860 tRef)
{
    Item_140CB4170* pResult = nullptr;
    if (IsValid(tRef))
    {
        if (Item_140CB4170* pEntry = GetEntry(tRef.nMode, tRef.nIndex))
            pResult = pEntry;
    }
    return pResult;
}
inline ItemRef_14047D860 MakeRef(int nMode, const Selection_14047D860& tSelection)
{
    ItemRef_14047D860 tRef = {nMode, tSelection.nIndex};
    return tRef;
}
// The place of the mode's selected character, looked up in its list.
inline Item_140CB4170* FindSelected()
{
    const Selection_14047D860& tSelection = GetSelection(g_0000000141C814A4);
    if (tSelection.bValid)
    {
        ItemRef_14047D860 tRef = MakeRef(GetList(g_0000000141C814A4), tSelection);
        return Find(tRef);
    }
    return nullptr;
}

// The selected character of the current mode's list, or null when none is selected.
// 0x000000014047D030
Item_140CB4170* sub_000000014047D030(struct Owner_140CB4170*)
{
    return FindSelected();
}

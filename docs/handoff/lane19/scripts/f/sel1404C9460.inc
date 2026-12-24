struct Item_140D37580;

// The chosen character's place in its list; bValid tells whether there is one.
struct Selection_1404C9C90
{
    unsigned long long nIndex;                         // 0x00
    bool bValid;                                       // 0x08
};

extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern Selection_1404C9C90 g_0000000141E157C8;   // 0x0000000141E157C8
extern Selection_1404C9C90 g_0000000141E157F0;   // 0x0000000141E157F0
extern void** g_0000000141E157D8;   // 0x0000000141E157D8
extern unsigned long long g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs the whole count; the other units read its low half
extern void** g_0000000141E15818;   // 0x0000000141E15818
extern unsigned long long g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs the whole count; the other units read its low half
// A place in the characters of a mode.
struct ItemRef_1404C9C90
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};
inline int GetList_1404C9460(int nMode)
{
    if (nMode == 1)
        return 0;
    return 1;
}
inline const Selection_1404C9C90& GetSelection_1404C9460(int nMode)
{
    if (nMode == 1)
        return g_0000000141E157C8;
    return g_0000000141E157F0;
}
inline unsigned long long GetCount_1404C9460(int nList)
{
    return nList == 0 ? g_0000000141E157E0 : g_0000000141E15820;
}
inline void** GetData_1404C9460(int nList)
{
    return nList == 0 ? g_0000000141E157D8 : g_0000000141E15818;
}
inline bool IsValid_1404C9460(ItemRef_1404C9C90 tRef)
{
    return !(GetCount_1404C9460(tRef.nMode) <= tRef.nIndex);
}
inline Item_140D37580* GetEntry_1404C9460(int nMode, unsigned long long nIndex)
{
    return (Item_140D37580*)GetData_1404C9460(nMode)[nIndex];
}
inline Item_140D37580* Find_1404C9460(ItemRef_1404C9C90 tRef)
{
    Item_140D37580* pResult = nullptr;
    if (IsValid_1404C9460(tRef))
    {
        if (Item_140D37580* pEntry = GetEntry_1404C9460(tRef.nMode, tRef.nIndex))
            pResult = pEntry;
    }
    return pResult;
}
inline ItemRef_1404C9C90 MakeRef_1404C9460(int nMode, const Selection_1404C9C90& tSelection)
{
    ItemRef_1404C9C90 tRef = {nMode, tSelection.nIndex};
    return tRef;
}
// The place of the mode's selected character, looked up in its list.
inline Item_140D37580* FindSelected_1404C9460()
{
    const Selection_1404C9C90& tSelection = GetSelection_1404C9460(g_0000000141D706B0);
    if (tSelection.bValid)
    {
        ItemRef_1404C9C90 tRef = MakeRef_1404C9460(GetList_1404C9460(g_0000000141D706B0), tSelection);
        return Find_1404C9460(tRef);
    }
    return nullptr;
}

// The selected character of the current mode's list, or null when none is selected. Kept in this unit, equal to its own address,
// so the compiler knows which registers it leaves alone, as link-time code generation did.
// 0x00000001404C9460
static __declspec(noinline) Item_140D37580* sub_00000001404C9460(struct Owner_140D37580*)
{
    return FindSelected_1404C9460();
}

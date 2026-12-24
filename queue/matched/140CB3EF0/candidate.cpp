// 0x0000000140CB3EF0  select a difficulty (0-2; above normal only when the selected character's progress allows it),
// remember it and move the difficulty selector onto its button
struct Item_140CB4170 { char aUnk000[0x122]; unsigned short nType; unsigned char nLevel; };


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

struct Owner_140CB4170;
struct Rect_140CB3EF0 { int x, y, w, h; };
struct Widget
{
    void* virtualTable;                     // 0x00
    const char* name;                       // 0x08
    char pad10[0x52 - 0x10];
    bool bFitToParent;                           // 0x52
    char pad53[0x58 - 0x53];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
    char pad68[0x70 - 0x68];
    Rect_140CB3EF0 tRect;                   // 0x70
};
// The verified search, kept in this unit for its register knowledge.
// 0x00000001405F7CC0
static __declspec(noinline) Widget* UI_FindDescendantByName(Widget* root, const char* name)
{
    Widget** end = root->begin + root->count;
    for (Widget** it = root->begin; it != end; ++it) {
        Widget* child = *it;
        const char* left = child->name;
        const char* right = name;
        unsigned int a = static_cast<unsigned char>(*left++);
        unsigned int b = static_cast<unsigned char>(*right++);
        while (a) {
            if (a != b)
                goto searchChildren;
            a = static_cast<unsigned char>(*left++);
            b = static_cast<unsigned char>(*right++);
        }
        if (a == b)
            return child;
    searchChildren:
        Widget* match = UI_FindDescendantByName(child, name);
        if (match)
            return match;
    }
    return nullptr;
}

struct OptionalInt_140CB3EF0
{
    int nValue;     // 0x00
    bool bHasValue; // 0x04

    void Assign(int nNew)
    {
        if (bHasValue)
            nValue = nNew;
        else
        {
            nValue = nNew;
            bHasValue = true;
        }
    }
};
extern OptionalInt_140CB3EF0 g_0000000141DBBE40; // 0x0000000141DBBE40

struct Owner_140CB4170
{
    Widget tRoot;                           // 0x00
    char pad80[0x168 - sizeof(Widget)];
    Widget* apButtons[3];                   // 0x168
    int nId;                                // 0x180

    void sub_0000000140CB3EF0(int nDifficulty);
};

inline bool Reached_140CB3EF0(const Item_140CB4170* pItem, unsigned short nClassic, unsigned short nExpansion)
{
    const unsigned short nProgress = pItem->nType & 0x1F00;
    return pItem->nLevel == 1 ? nProgress >= nClassic : nProgress >= nExpansion;
}

inline int Limit_140CB3EF0(const Item_140CB4170* pItem, int nDifficulty)
{
    if (nDifficulty == 1)
    {
        if (!Reached_140CB3EF0(pItem, 0x400, 0x500))
            return 0;
    }
    else if (nDifficulty == 2)
    {
        if (!Reached_140CB3EF0(pItem, 0x800, 0xA00))
            return 0;
    }
    return nDifficulty;
}

// 0x0000000140CB3EF0
void Owner_140CB4170::sub_0000000140CB3EF0(int nDifficulty)
{
    if (nDifficulty < 0)
        return;
    if (static_cast<unsigned int>(nDifficulty) >= 3)
        return;
    Item_140CB4170* pItem = sub_000000014047D030(this);
    if (pItem)
    {
        nDifficulty = Limit_140CB3EF0(pItem, nDifficulty);
    }
    Widget* pButton = apButtons[nDifficulty];
    nId = nDifficulty;
    g_0000000141DBBE40.Assign(nDifficulty);
    Widget* pSelector = UI_FindDescendantByName(&tRoot, "DifficultySelector");
    if (pSelector)
    {
        Rect_140CB3EF0 tRect;
        if (pButton->bFitToParent)
        {
            tRect.x = 0;
            tRect.y = 0;
        }
        else
            tRect = pButton->tRect;
        pSelector->tRect.y = tRect.y;
        pSelector->tRect.x = tRect.x;
    }
}

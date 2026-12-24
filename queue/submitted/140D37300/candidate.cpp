// 0x0000000140D37300  select a difficulty (0-2; above normal only when the selected character's progress allows it),
// remember it and move the difficulty selector onto its button
struct Item_140D37580 { char aUnk000[0x122]; unsigned short nType; unsigned char nLevel; };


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

struct Owner_140D37580;
struct Rect_140D37300 { int x, y, w, h; };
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
    Rect_140D37300 tRect;                   // 0x70
};
// The verified search, kept in this unit for its register knowledge.
// 0x0000000140667600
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

struct OptionalInt_140D37300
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
extern OptionalInt_140D37300 g_0000000141EAB218; // 0x0000000141EAB218

struct Owner_140D37580
{
    Widget tRoot;                           // 0x00
    char pad80[0x168 - sizeof(Widget)];
    Widget* apButtons[3];                   // 0x168
    int nId;                                // 0x180

    void sub_0000000140D37300(int nDifficulty);
};

inline bool Reached_140D37300(const Item_140D37580* pItem, unsigned short nClassic, unsigned short nExpansion)
{
    const unsigned short nProgress = pItem->nType & 0x1F00;
    return pItem->nLevel == 1 ? nProgress >= nClassic : nProgress >= nExpansion;
}

inline int Limit_140D37300(const Item_140D37580* pItem, int nDifficulty)
{
    if (nDifficulty == 1)
    {
        if (!Reached_140D37300(pItem, 0x400, 0x500))
            return 0;
    }
    else if (nDifficulty == 2)
    {
        if (!Reached_140D37300(pItem, 0x800, 0xA00))
            return 0;
    }
    return nDifficulty;
}

// 0x0000000140D37300
void Owner_140D37580::sub_0000000140D37300(int nDifficulty)
{
    if (nDifficulty < 0)
        return;
    if (static_cast<unsigned int>(nDifficulty) >= 3)
        return;
    Item_140D37580* pItem = sub_00000001404C9460(this);
    if (pItem)
    {
        nDifficulty = Limit_140D37300(pItem, nDifficulty);
    }
    Widget* pButton = apButtons[nDifficulty];
    nId = nDifficulty;
    g_0000000141EAB218.Assign(nDifficulty);
    Widget* pSelector = UI_FindDescendantByName(&tRoot, "DifficultySelector");
    if (pSelector)
    {
        Rect_140D37300 tRect;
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

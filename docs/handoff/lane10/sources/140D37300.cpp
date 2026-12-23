// 0x0000000140D37300  select a difficulty (0-2; above normal only when the selected character's progress allows it),
// remember it and move the difficulty selector onto its button
struct Item_140D37580 { char aUnk000[0x122]; unsigned short nType; unsigned char nLevel; };

// The selected character of one roster.
struct Roster_1404C9460
{
    unsigned long long nSelected;           // 0x00
    bool bSelected;                         // 0x08
    Item_140D37580** ppItems;               // 0x10
    unsigned long long nCount;              // 0x18
};
extern int g_0000000141D706B0; // 0x0000000141D706B0
extern Roster_1404C9460 g_0000000141E157C8; // 0x0000000141E157C8
extern Roster_1404C9460 g_0000000141E157F0; // 0x0000000141E157F0

struct Owner_140D37580;
// The selected character, from the roster of the current mode. Kept in this unit so the compiler knows which
// registers it leaves alone, as LTCG did.
// 0x00000001404C9460
static __declspec(noinline) Item_140D37580* sub_00000001404C9460(Owner_140D37580*)
{
    bool bFirst = g_0000000141D706B0 == 1;
    Roster_1404C9460* pRoster = bFirst ? &g_0000000141E157C8 : &g_0000000141E157F0;
    if (!pRoster->bSelected)
        return nullptr;
    unsigned long long nIndex = pRoster->nSelected;
    if (nIndex >= (bFirst ? g_0000000141E157C8.nCount : g_0000000141E157F0.nCount))
        return nullptr;
    Item_140D37580* pItem = (bFirst ? g_0000000141E157C8.ppItems : g_0000000141E157F0.ppItems)[nIndex];
    return pItem ? pItem : nullptr;
}

struct Rect_140D37300 { int x, y, w, h; };
struct Widget
{
    void* virtualTable;                     // 0x00
    const char* name;                       // 0x08
    char pad10[0x52 - 0x10];
    bool bHidden;                           // 0x52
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

inline void Limit2_140D37300(const Item_140D37580* pItem, int& nDifficulty)
{
    if (nDifficulty == 1)
    {
        if (!Reached_140D37300(pItem, 0x400, 0x500))
            nDifficulty = 0;
    }
    else if (nDifficulty == 2)
    {
        if (!Reached_140D37300(pItem, 0x800, 0xA00))
            nDifficulty = 0;
    }
}

inline int Limit3_140D37300(const Item_140D37580* pItem, int nDifficulty)
{
    int nAllowed = nDifficulty;
    if (nDifficulty == 1)
    {
        if (!Reached_140D37300(pItem, 0x400, 0x500))
            nAllowed = 0;
    }
    else if (nDifficulty == 2)
    {
        if (!Reached_140D37300(pItem, 0x800, 0xA00))
            nAllowed = 0;
    }
    return nAllowed;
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
        if (pButton->bHidden)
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

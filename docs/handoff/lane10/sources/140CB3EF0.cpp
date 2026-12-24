// 0x0000000140CB3EF0  select a difficulty (0-2; above normal only when the selected character's progress allows it),
// remember it and move the difficulty selector onto its button
struct Item_140CB4170 { char aUnk000[0x122]; unsigned short nType; unsigned char nLevel; };

// The selected character of one roster.
struct Roster_14047D030
{
    unsigned long long nSelected;           // 0x00
    bool bSelected;                         // 0x08
    Item_140CB4170** ppItems;               // 0x10
    unsigned long long nCount;              // 0x18
};
extern int g_0000000141C814A4; // 0x0000000141C814A4
extern Roster_14047D030 g_0000000141D26548; // 0x0000000141D26548
extern Roster_14047D030 g_0000000141D26570; // 0x0000000141D26570

struct Owner_140CB4170;
// The selected character, from the roster of the current mode. Kept in this unit so the compiler knows which
// registers it leaves alone, as LTCG did.
// 0x000000014047D030
static __declspec(noinline) Item_140CB4170* sub_000000014047D030(Owner_140CB4170*)
{
    bool bFirst = g_0000000141C814A4 == 1;
    Roster_14047D030* pRoster = bFirst ? &g_0000000141D26548 : &g_0000000141D26570;
    if (!pRoster->bSelected)
        return nullptr;
    unsigned long long nIndex = pRoster->nSelected;
    if (nIndex >= (bFirst ? g_0000000141D26548.nCount : g_0000000141D26570.nCount))
        return nullptr;
    Item_140CB4170* pItem = (bFirst ? g_0000000141D26548.ppItems : g_0000000141D26570.ppItems)[nIndex];
    return pItem ? pItem : nullptr;
}

struct Rect_140CB3EF0 { int x, y, w, h; };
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

inline void Limit2_140CB3EF0(const Item_140CB4170* pItem, int& nDifficulty)
{
    if (nDifficulty == 1)
    {
        if (!Reached_140CB3EF0(pItem, 0x400, 0x500))
            nDifficulty = 0;
    }
    else if (nDifficulty == 2)
    {
        if (!Reached_140CB3EF0(pItem, 0x800, 0xA00))
            nDifficulty = 0;
    }
}

inline int Limit3_140CB3EF0(const Item_140CB4170* pItem, int nDifficulty)
{
    int nAllowed = nDifficulty;
    if (nDifficulty == 1)
    {
        if (!Reached_140CB3EF0(pItem, 0x400, 0x500))
            nAllowed = 0;
    }
    else if (nDifficulty == 2)
    {
        if (!Reached_140CB3EF0(pItem, 0x800, 0xA00))
            nAllowed = 0;
    }
    return nAllowed;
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

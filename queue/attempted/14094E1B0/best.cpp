// Fills a selection from a source list: records the mode and the owner's id, then lists the index of every item
// that is selected (or every item when the owner selects all), marking the selection partial when some were left out.
struct Array_1407E61B0 {void* pData;unsigned nSize,nCapacity;};
bool sub_00000001407E61B0(Array_1407E61B0*,unsigned); // 0x00000001407E61B0
extern int g_0000000141D38140; // 0x0000000141D38140

struct Pick_14094E1B0
{
    int nKind;          // 0x00
    unsigned int nItem; // 0x04
};

struct Info_14094E1B0
{
    unsigned long long nId;     // 0x00
    unsigned int nPart;         // 0x08

    Info_14094E1B0() {}
    Info_14094E1B0(unsigned long long id, unsigned int part) : nId(id), nPart(part) {}
};

struct Owner_14094E1B0
{
    char pad00[0x10];
    unsigned long long nId;     // 0x10
    unsigned int nPart;         // 0x18
    char pad1C[0x08];
    unsigned char nFlags;       // 0x24
    char pad25[0x1B];
    int nMode;                  // 0x40
};

struct Item_14094E1B0
{
    char pad00[0x48];
    bool bSelected;             // 0x48
    char pad49[0x07];
};

struct Source_14094E1B0
{
    Item_14094E1B0* pItems;     // 0x00
    unsigned int nCount;        // 0x08
};

struct Selection_14094E1B0
{
    unsigned int nType;                 // 0x00
    char pad04[0x04];
    Info_14094E1B0 tInfo;               // 0x08
    Array_1407E61B0 tPicks;             // 0x18
    char pad28[0x22];
    bool bEnabled;                      // 0x4A
};

inline bool Resize_14094E1B0(Array_1407E61B0* pArray, unsigned int nSize)
{
    if (nSize > pArray->nCapacity)
    {
        unsigned int nCount;
        if (!nSize)
            nCount = 8;
        else
        {
            nCount = nSize + 8 + (nSize >> 1);
            if (nCount < nSize)
                return false;
        }
        if (!sub_00000001407E61B0(pArray, nCount))
            return false;
    }
    pArray->nSize = nSize;
    return true;
}

// 0x000000014094E1B0
bool sub_000000014094E1B0(Owner_14094E1B0* pOwner, Source_14094E1B0* pSource, Selection_14094E1B0* pSelection, bool bAll)
{
    bool bTakeAll = (pOwner->nFlags & 1) || bAll;
    unsigned int nType = 0xC00;
    switch (pOwner->nMode)
    {
    case 0:
        nType = 0xC00;
        break;
    case 1:
    case 2:
        nType = 0x4C00;
        break;
    }
    bool bEnabled = pSelection->bEnabled;
    if (bEnabled)
    {
        Info_14094E1B0 tInfo(pOwner->nId, pOwner->nPart);
        pSelection->nType = nType;
        pSelection->tInfo = tInfo;
    }
    unsigned int nCount = pSource->nCount;
    bool bPartial = false;
    if (nCount > pSelection->tPicks.nCapacity && !sub_00000001407E61B0(&pSelection->tPicks, nCount))
        return false;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (bTakeAll || pSource->pItems[i].bSelected)
        {
            if (!Resize_14094E1B0(&pSelection->tPicks, pSelection->tPicks.nSize + 1))
                return false;
            unsigned int nIndex = pSelection->tPicks.nSize - 1;
            if (nIndex == g_0000000141D38140)
                return false;
            ((Pick_14094E1B0*)pSelection->tPicks.pData)[nIndex].nKind = 1;
            ((Pick_14094E1B0*)pSelection->tPicks.pData)[pSelection->tPicks.nSize - 1].nItem = i;
        }
        else
        {
            bPartial = true;
        }
    }
    if (bPartial && bEnabled)
        pSelection->nType |= 1;
    return true;
}

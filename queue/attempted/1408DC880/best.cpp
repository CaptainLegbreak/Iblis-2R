// Fills a selection from a source list: records the mode and the owner's id, then lists the index of every item
// that is selected (or every item when the owner selects all), marking the selection partial when some were left out.
struct Array_140775090 {void* pData;unsigned nSize,nCapacity;};
bool sub_0000000140775090(Array_140775090*,unsigned); // 0x0000000140775090
extern int g_0000000141C48F60; // 0x0000000141C48F60

struct Pick_1408DC880
{
    int nKind;          // 0x00
    unsigned int nItem; // 0x04
};

struct Info_1408DC880
{
    unsigned long long nId;     // 0x00
    unsigned int nPart;         // 0x08

    Info_1408DC880() {}
    Info_1408DC880(unsigned long long id, unsigned int part) : nId(id), nPart(part) {}
};

struct Owner_1408DC880
{
    char pad00[0x10];
    unsigned long long nId;     // 0x10
    unsigned int nPart;         // 0x18
    char pad1C[0x08];
    unsigned char nFlags;       // 0x24
    char pad25[0x1B];
    int nMode;                  // 0x40
};

struct Item_1408DC880
{
    char pad00[0x48];
    bool bSelected;             // 0x48
    char pad49[0x07];
};

struct Source_1408DC880
{
    Item_1408DC880* pItems;     // 0x00
    unsigned int nCount;        // 0x08
};

struct Selection_1408DC880
{
    unsigned int nType;                 // 0x00
    char pad04[0x04];
    Info_1408DC880 tInfo;               // 0x08
    Array_140775090 tPicks;             // 0x18
    char pad28[0x22];
    bool bEnabled;                      // 0x4A
};

inline bool Resize_1408DC880(Array_140775090* pArray, unsigned int nSize)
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
        if (!sub_0000000140775090(pArray, nCount))
            return false;
    }
    pArray->nSize = nSize;
    return true;
}

// 0x00000001408DC880
bool sub_00000001408DC880(Owner_1408DC880* pOwner, Source_1408DC880* pSource, Selection_1408DC880* pSelection, bool bAll)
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
        Info_1408DC880 tInfo(pOwner->nId, pOwner->nPart);
        pSelection->nType = nType;
        pSelection->tInfo = tInfo;
    }
    unsigned int nCount = pSource->nCount;
    bool bPartial = false;
    if (nCount > pSelection->tPicks.nCapacity && !sub_0000000140775090(&pSelection->tPicks, nCount))
        return false;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (bTakeAll || pSource->pItems[i].bSelected)
        {
            if (!Resize_1408DC880(&pSelection->tPicks, pSelection->tPicks.nSize + 1))
                return false;
            unsigned int nIndex = pSelection->tPicks.nSize - 1;
            if (nIndex == g_0000000141C48F60)
                return false;
            ((Pick_1408DC880*)pSelection->tPicks.pData)[nIndex].nKind = 1;
            ((Pick_1408DC880*)pSelection->tPicks.pData)[pSelection->tPicks.nSize - 1].nItem = i;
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


struct D2DynamicPathStrc { unsigned short wOffsetX,wPosX,wOffsetY,wPosY; };

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) {return hPath->wPosX;}
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) {return hPath->wPosY;}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

struct Entry_1401D9420
{
    int nUnknown00;                 // 0x00
    int nX;                         // 0x04  position in eighths
    int nY;                         // 0x08
    D2UnitStrc* pUnit;              // 0x10
    Entry_1401D9420* pNext;         // 0x18
};

struct EntryList_1401D9420
{
    char aUnknown00[0x10];
    Entry_1401D9420* pHead;         // 0x10
};

struct EntryPool_1401D9420
{
    unsigned int nFlags;                    // 0x00
    char aUnknown04[4];
    Entry_1401D9420 aEntries[3000];         // 0x08
    unsigned int nUsed;                     // 0x17708
};

// Takes the next pool entry for a unit at its position (in eighths) and appends it to the end of the list.
// 0x00000001401D9420
void sub_00000001401D9420(EntryPool_1401D9420* pPool, EntryList_1401D9420* pList, D2UnitStrc* pUnit)
{
    unsigned int nIndex = pPool->nUsed++;
    if (nIndex >= 3000)
        return;
    Entry_1401D9420* pEntry = &pPool->aEntries[nIndex];
    pEntry->nUnknown00 = 0;
    pEntry->pUnit = pUnit;
    pEntry->pNext = nullptr;
    pEntry->nX = UNITS_GetXPosition(pUnit) * 8;
    pEntry->nY = UNITS_GetYPosition(pUnit) * 8;
    pPool->nFlags |= 8;
    Entry_1401D9420* pNode = pList->pHead;
    if (!pNode)
    {
        pList->pHead = pEntry;
        return;
    }
    Entry_1401D9420* pLast;
    do
    {
        pLast = pNode;
        pNode = pNode->pNext;
    } while (pNode);
    pLast->pNext = pEntry;
}

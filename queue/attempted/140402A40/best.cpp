struct D2GameStrc;
struct D2ActiveRoomStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};
struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct TaggedSlot140405C70;
void sub_0000000140405C70(TaggedSlot140405C70* pSlot);   // 0x0000000140405C70

struct D2ListAllocator;
struct D2ListAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(D2ListAllocator*, void*);   // 0x20
};
struct D2ListAllocator
{
    const D2ListAllocatorVTable* pVTable;   // 0x00
};

struct D2FilterSlot
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
    };

    D2FilterSlot() : aInlineData{}
    {
        nTaggedObject = 1;
    }
    ~D2FilterSlot()
    {
        sub_0000000140405C70(reinterpret_cast<TaggedSlot140405C70*>(this));
    }
};

struct D2FindUnitsArgs;

struct D2FoundUnit
{
    D2UnitStrc* pUnit;                      // 0x00
    int nDistance;                          // 0x08
};
struct D2FoundUnitList
{
    D2FoundUnit* pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char aInline[8 * sizeof(D2FoundUnit)];  // 0x18

    D2FoundUnitList() : nCount(0)
    {
        pData = reinterpret_cast<D2FoundUnit*>(aInline);
        nCapacity = 0x8000000000000008ULL;
    }
    ~D2FoundUnitList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            D2ListAllocator* const pAllocator = reinterpret_cast<D2ListAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
            pData = nullptr;
        }
    }
    D2FoundUnit* begin() { return pData; }
    D2FoundUnit* end() { return pData + nCount; }
};
struct D2FindUnitsContext
{
    const D2FindUnitsArgs* pArgs;           // 0x00
    D2FoundUnitList* pList;                 // 0x08
    bool bStop;                             // 0x10
};
struct D2NearerUnit {};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001403ACFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nUnused, int nUnused9, int nUnused10);   // 0x00000001403ACFE0
int sub_00000001403ADDB0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x00000001403ADDB0
void sub_00000001403B7F60(D2FoundUnit* pFirst, D2FoundUnit* pLast, long long nIdeal, D2NearerUnit tLess);   // 0x00000001403B7F60

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline D2CoordStrc UNITS_GetCoords(D2UnitStrc* pUnit)
{
    D2CoordStrc tCoord;
    tCoord.nX = UNITS_GetXPosition(pUnit);
    tCoord.nY = UNITS_GetYPosition(pUnit);
    return tCoord;
}

struct D2FindUnitsArgs
{
    D2FindUnitsArgs(const D2CoordStrc* pCoord, D2UnitStrc* pUnit)
    {
        if (pCoord)
            tCoord = *pCoord;
        else
            tCoord = UNITS_GetCoords(pUnit);
    }

    D2CoordStrc tCoord = {0, 0};                // 0x00
    int nRange = 0;                         // 0x08
    unsigned int dwFilter = 0x8783;         // 0x0C
    int nMode = 0;                          // 0x10
    D2FilterSlot tFilter;                   // 0x18
};

struct D2UnitSearch
{
    D2FindUnitsArgs tArgs;                  // 0x00
    D2FoundUnitList tList;                  // 0x40

    D2UnitSearch(const D2CoordStrc* pCoord, D2UnitStrc* pUnit) : tArgs(pCoord, pUnit) {}
};

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nUnused)
{
    if (!pGame || !pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nUnused, 0, 1);
}

inline void SKILLS_FindSortedUnits(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2FindUnitsArgs& tArgs, D2FoundUnitList& tList)
{
    if (!pGame || !pUnit)
        return;
    D2FindUnitsContext tContext;
    tContext.bStop = false;
    tContext.pArgs = &tArgs;
    tContext.pList = &tList;
    SKILLS_FindTargetsAtPosition(pGame, pUnit, tArgs.tCoord.nX, tArgs.tCoord.nY, tArgs.nRange, tArgs.dwFilter, sub_00000001403ADDB0, &tContext, 0);
    sub_00000001403B7F60(tList.begin(), tList.end(), tList.end() - tList.begin(), D2NearerUnit());
}

// Finds the nearest unit around a point, or around a unit when no point is given. Without a center unit, a first hit at
// distance zero is passed over for the next one.
// 0x0000000140402A40
D2UnitStrc* sub_0000000140402A40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, D2UnitStrc* pCenter, const D2CoordStrc* pCoord)
{
    D2UnitStrc* pTarget = pCenter ? pCenter : pUnit;
    D2UnitSearch tSearch(pCoord, pTarget);
    tSearch.tArgs.nRange = nRange;
    tSearch.tArgs.nMode = 2;
    SKILLS_FindSortedUnits(pGame, pTarget, tSearch.tArgs, tSearch.tList);
    D2UnitStrc* pResult = nullptr;
    if (tSearch.tList.nCount)
    {
        if (!pCenter && tSearch.tList.nCount > 1 && !tSearch.tList.pData[0].nDistance)
            pResult = tSearch.tList.pData[1].pUnit;
        else
            pResult = tSearch.tList.pData[0].pUnit;
    }
    return pResult;
}

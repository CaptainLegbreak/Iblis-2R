struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nGameX;                             // 0x10
    int nGameY;                             // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
};
struct Game_140362E60
{
    char pad000[0x106];
    unsigned char nQueue;                   // 0x106
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2ActiveRoomStrc;

struct Params_140362E60
{
    int nType;                              // 0x00
    int n04;                                // 0x04
    long long n08;                          // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    long long n18;                          // 0x18
    int nFirst;                             // 0x20
    int nSecond;                            // 0x24
    int nThird;                             // 0x28
    int n2C;                                // 0x2C
    long long n30, n38, n40, n48, n50;      // 0x30
};

struct UnitArray_140351370
{
    D2UnitStrc** pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    UnitArray_140351370() : pData(nullptr), nSize(0), nCapacity(0) {}
    D2UnitStrc** begin() { return pData; }
    D2UnitStrc** end() { return pData + nSize; }
    __forceinline ~UnitArray_140351370()
    {
        if (nCapacity >= 0)
            sub_0000000140B3AC60()->Free(pData);
    }
};

// The search for the units around a point, and what it found.
struct Event_140362E60
{
    UnitArray_140351370 tUnits;             // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x18
    int (*pfnFilter)(void*, void*, void*);                            // 0x20
    Params_140362E60* pParams;              // 0x28
    int n30;                                // 0x30
    int nFirst;                             // 0x34
    int nSecond;                            // 0x38
    int nThird;                             // 0x3C
};

struct D2UnitFindDataStrc;
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(unsigned char bFlag, D2UnitFindDataStrc* pUnitFindData);   // 0x0000000140295F50
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_000000014036A6F0(void*, void*, void*);   // 0x000000014036A6F0

static __forceinline int UnitGetGameX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nGameX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline int UnitGetGameY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nGameY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

// Finds a corpse within 10 of the target for a skill: the first unit there that the filter accepts, or none.
// 0x000000014036A730
D2UnitStrc* sub_000000014036A730(Game_140362E60* pGame, void* pSource, D2UnitStrc* pUnit, void* pUnused, int nSkillLevel)
{
    if (!pSource || nSkillLevel <= 0)
        return nullptr;
    if (!pUnit)
        return nullptr;
    const int nRange = 10;
    const int nX = UnitGetGameX(pUnit);
    const int nY = UnitGetGameY(pUnit);

    Params_140362E60 tParams = {};
    tParams.nType = 0x1002;
    tParams.nFirst = nX;
    tParams.nSecond = nY;
    tParams.nThird = nRange;
    Event_140362E60 tEvent = {};
    tEvent.pRoom = UNITS_GetRoom(pUnit);
    tEvent.pfnFilter = sub_000000014036A6F0;
    tEvent.pParams = &tParams;
    tEvent.n30 = 0;
    tEvent.nFirst = nX;
    tEvent.nSecond = nY;
    tEvent.nThird = nRange;
    UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(pGame->nQueue, reinterpret_cast<D2UnitFindDataStrc*>(&tEvent));

    D2UnitStrc* pFound = nullptr;
    if (tEvent.tUnits.nSize != 0)
        pFound = tEvent.tUnits.pData[0];
    return pFound;
}

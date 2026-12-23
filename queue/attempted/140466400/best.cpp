struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2UnitFindArgStrc
{
    int nFlags;                             // 0x00
    int n04;                                // 0x04
    long long n08;                          // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    long long n18;                          // 0x18
    int nX;                                 // 0x20
    int nY;                                 // 0x24
    int nSize;                              // 0x28
    int n2C;                                // 0x2C
    long long n30, n38, n40, n48, n50;      // 0x30
};

struct UnitArray_140466400
{
    D2UnitStrc** pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    UnitArray_140466400() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~UnitArray_140466400()
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

struct Event_1403AEB70
{
    UnitArray_140466400 tUnits;             // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x18
    void* p20;                              // 0x20
    D2UnitFindArgStrc* pParams;             // 0x28
    int n30;                                // 0x30
    int nFirst;                             // 0x34
    int nSecond;                            // 0x38
    int nThird;                             // 0x3C
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
};

struct Game;
struct Unit;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001402DFEC0(unsigned char nQueue, Event_1403AEB70* pEvent);   // 0x00000001402DFEC0
int sub_0000000140284550(D2UnitStrc* pUnit);   // 0x0000000140284550
int sub_0000000140379B10(Game* pGame, Unit* pAttacker, Unit* pDefender, bool bCheckHostile);   // 0x0000000140379B10

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

// SKILLS_FindUseableCorpse (Iblis-Codex): returns the first corpse around the unit that a skill may use and that was
// hostile to it.
// 0x0000000140466400
D2UnitStrc* sub_0000000140466400(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, int nUnitSize)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nX = UNITS_GetX(pUnit);
    const int nY = UNITS_GetY(pUnit);

    D2UnitFindArgStrc tArg{};
    tArg.nFlags = 0x1002;
    tArg.pUnit = pUnit;
    tArg.nX = nX;
    tArg.nY = nY;
    tArg.nSize = nUnitSize;

    Event_1403AEB70 tFind{};
    tFind.pRoom = pRoom;
    tFind.p20 = nullptr;
    tFind.pParams = &tArg;
    tFind.n30 = 0;
    tFind.nFirst = nX;
    tFind.nSecond = nY;
    tFind.nThird = nUnitSize;
    sub_00000001402DFEC0(pGame->nVersion, &tFind);

    D2UnitStrc** ppEnd = tFind.tUnits.pData + tFind.tUnits.nCount;
    for (D2UnitStrc** pp = tFind.tUnits.pData; pp != ppEnd; ++pp)
    {
        D2UnitStrc* pFound = *pp;
        if (sub_0000000140284550(pFound) && sub_0000000140379B10((Game*)pGame, (Unit*)pUnit, (Unit*)pFound, true))
            return pFound;
    }
    return nullptr;
}

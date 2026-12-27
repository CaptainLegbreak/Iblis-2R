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
struct D2MissileDataStrc
{
    char unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    float flCurrentFrame;                   // 0x14
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x30[8];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
    char unk0x40[0xEC];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x8D];
    unsigned char nDataSet;                 // 0x1BD
};
struct Record_1401B7560
{
    char unk0x000[0x1C8];
    int nMinimum;                           // 0x1C8
    int nRangePerLevel;                     // 0x1CC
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
    void* p20;                              // 0x20
    Params_140362E60* pParams;              // 0x28
    int n30;                                // 0x30
    int nFirst;                             // 0x34
    int nSecond;                            // 0x38
    int nThird;                             // 0x3C
};
struct D2UnitFindDataStrc;
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(unsigned char bFlag, D2UnitFindDataStrc* pUnitFindData);   // 0x0000000140295F50

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_00000001401111A0(D2UnitStrc* pOwner, int nMissileId, int nX, int nY, int nSkillId, int nSkillLevel, int nCastId, int n8, int n9);   // 0x00000001401111A0

static __forceinline unsigned char UnitGetVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}

static __forceinline int SkillGetRange(unsigned char nVersion, int nSkillId, int nSkillLevel)
{
    const Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    if (nSkillLevel <= 0)
        return 0;
    return pRecord->nMinimum + (nSkillLevel - 1) * pRecord->nRangePerLevel;
}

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

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static __forceinline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    const unsigned int nValue = SEED_RollRandomNumber(pSeed);
    if (nMax & (nMax - 1))
        return nValue % nMax;
    return nValue & (nMax - 1);
}

static __forceinline int UnitGetType(const D2UnitStrc* p)
{
    if (!p)
        return 6;
    return p->dwUnitType;
}

static __forceinline int MISSILE_GetRange(D2UnitStrc* pMissile)
{
    if (!pMissile || UnitGetType(pMissile) != 3)
        return 0;
    const D2MissileDataStrc* pData = pMissile->pMissileData;
    if (!pData)
        return 0;
    return pData->nTotalFrames;
}

static __forceinline void MISSILE_SetRange(D2UnitStrc* pMissile, int nRange)
{
    if (!pMissile || UnitGetType(pMissile) != 3)
        return;
    D2MissileDataStrc* pData = pMissile->pMissileData;
    if (!pData)
        return;
    const int nMin = -32768;
    const int nMax = 32767;
    const int& nLow = nRange > nMin ? nRange : nMin;
    const int& nValue = nLow < nMax ? nLow : nMax;
    pData->nTotalFrames = (short)nValue;
}

static __forceinline void MISSILE_SetRemaining(D2UnitStrc* pMissile, int nFrames)
{
    if (!pMissile || UnitGetType(pMissile) != 3)
        return;
    D2MissileDataStrc* pData = pMissile->pMissileData;
    if (!pData)
        return;
    pData->flCurrentFrame = (float)(nFrames * 40);
}

// Sends a missile from the caster at each unit around it, each with a range that differs a little.
// 0x00000001401BB4D0
int sub_00000001401BB4D0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nVersion = UnitGetVersion(pUnit);
    const int nRange = SkillGetRange(nVersion, 285, nSkillLevel);
    const int nX = UnitGetGameX(pUnit);
    const int nY = UnitGetGameY(pUnit);

    Params_140362E60 tParams = {};
    tParams.nType = 0x3002;
    tParams.pUnit = pUnit;
    tParams.nFirst = nX;
    tParams.nSecond = nY;
    tParams.nThird = nRange;
    Event_140362E60 tEvent;
    tEvent.pRoom = UNITS_GetRoom(pUnit);
    tEvent.p20 = nullptr;
    tEvent.pParams = &tParams;
    tEvent.n30 = tParams.nType;
    tEvent.nFirst = nX;
    tEvent.nSecond = nY;
    tEvent.nThird = nRange;
    UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(nVersion, reinterpret_cast<D2UnitFindDataStrc*>(&tEvent));

    for (D2UnitStrc* pFound : tEvent.tUnits)
    {
        const int nCastId = pUnit->dwOwnerGUID;
        const int nFoundY = UnitGetGameY(pFound);
        const int nFoundX = UnitGetGameX(pFound);
        D2UnitStrc* pMissile = sub_00000001401111A0(pUnit, 587, nFoundX, nFoundY, nSkillId, nSkillLevel, nCastId, 0, 0);
        if (pMissile)
        {
            int nMissileRange = MISSILE_GetRange(pMissile);
            nMissileRange = nMissileRange + SEED_RollLimitedRandomNumber(&pUnit->tSeed, 20) - 10;
            MISSILE_SetRange(pMissile, nMissileRange);
            MISSILE_SetRemaining(pMissile, nMissileRange);
        }
    }
    return 1;
}

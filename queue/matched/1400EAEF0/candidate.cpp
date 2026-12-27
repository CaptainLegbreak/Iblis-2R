#include "D2Assert.h"

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
    unsigned int dwClassId;                 // 0x004
    int id;                                 // 0x008
    unsigned int mode;                // 0x00C
    char unk0x10[0x28];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                   // 0x124
    unsigned int secondaryFlags;                  // 0x128
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};

struct D2ItemsTxt
{
    char unk0x00[0xE4];
    unsigned char nFlags;                   // 0xE4
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0

struct Object_1400EAEF0
{
    char unk0x00[0x27];
    unsigned char nFlags;                   // 0x27
};

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
int sub_000000014006BC80(Unit* pUnit, void* pA, int nB, int nC, int nD);   // 0x000000014006BC80
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit_140281A90;
int sub_0000000140281A90(Unit_140281A90* pUnit, int nX, int nY);   // 0x0000000140281A90

int sub_00000001400EAE90(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001400EAE90
typedef int (*UnitFindCallback)(unsigned char nVersion, D2UnitStrc* pUnit);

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

static __forceinline int UnitIsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 1:
        switch (pUnit->mode)
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch (pUnit->mode)
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}

static __forceinline int SkillGetId(const D2SkillStrc* pSkill)
{
    if (!pSkill)
        return 0;
    return pSkill->pSkillsTxt->nSkillId;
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

static __forceinline int ItemHasTargetFlag(unsigned char nVersion, int nClassId)
{
    D2ItemsTxt* pItemsTxtRecord = (D2ItemsTxt*)sub_0000000140214DE0(nVersion, nClassId);
    D2_ASSERT(pItemsTxtRecord);
    return pItemsTxtRecord->nFlags & 2 ? 1 : 0;
}

static __forceinline D2ActiveRoomStrc* GetPlayerRoom()
{
    D2UnitStrc* pPlayer = (D2UnitStrc*)sub_000000014006B290(g_PlayerIndex);
    return pPlayer ? UNITS_GetRoom(pPlayer) : nullptr;
}

// Picks the unit that a skill should aim at: the unit under the cursor when it fits, or else the nearest one that the skill
// can hit. The point it aims at goes to pnX and pnY.
// 0x00000001400EAEF0
D2UnitStrc* sub_00000001400EAEF0(unsigned char nVersion, D2SkillStrc* pSkill, D2UnitStrc* pUnit, int* pnX, int* pnY, Object_1400EAEF0* pInput)
{
    if (pUnit && pInput->nFlags & 1 && UnitIsDead(pUnit))
        return pUnit;
    if (pUnit)
    {
        *pnX = UnitGetGameX(pUnit);
        *pnY = UnitGetGameY(pUnit);
    }

    int nFlags = 0x2002;
    if (pInput->nFlags & 1)
        nFlags |= 0x1000;
    else
        nFlags |= 1;
    UnitFindCallback pfnCallback = nullptr;
    const int nSkillId = SkillGetId(pSkill);
    if (nSkillId == 90)
    {
        if (pUnit && pUnit->dwUnitType == 4 && ItemHasTargetFlag(nVersion, pUnit->dwClassId))
            return pUnit;
        nFlags = 0x20;
        pfnCallback = sub_00000001400EAE90;
    }

    Params_140362E60 tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.nType = nFlags;
    tParams.pUnit = (D2UnitStrc*)sub_000000014006B290(g_PlayerIndex);
    tParams.nFirst = *pnX;
    tParams.nSecond = *pnY;
    tParams.nThird = 9;
    Event_140362E60 tEvent;
    tEvent.pRoom = GetPlayerRoom();
    tEvent.p20 = (void*)pfnCallback;
    tEvent.pParams = &tParams;
    tEvent.n30 = nFlags;
    tEvent.nFirst = *pnX;
    tEvent.nSecond = *pnY;
    tEvent.nThird = 9;
    UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(nVersion, reinterpret_cast<D2UnitFindDataStrc*>(&tEvent));

    int nBestDistance = 10;
    for (D2UnitStrc* pFound : tEvent.tUnits)
    {
        const int nDistance = sub_0000000140281A90((Unit_140281A90*)pFound, *pnX, *pnY);
        if (sub_000000014006BC80((Unit*)pFound, nullptr, 0, -1, nSkillId) && nDistance < nBestDistance)
        {
            pUnit = pFound;
            nBestDistance = nDistance;
        }
    }
    return pUnit;
}

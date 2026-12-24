#include <new>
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int id;                                 // 0x008
    char unk0x0C[0xDC];
    int nOwnerType;                        // 0x0E8
    int nOwnerId;                          // 0x0EC
    char unk0xF0[0x38];
    unsigned int secondaryFlags;                 // 0x128
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag);   // 0x0000000140379B10
int sub_00000001402948B0(int nX, int nY, D2UnitStrc* pUnit, unsigned int nMask);   // 0x00000001402948B0

// The list of a damage record; a negative capacity marks storage it does not own.
struct DamageList
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline ~DamageList()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct DamageCallback
{
    Tagged14005F1C0 tTarget;                // 0x00
    char aStorage[0x20];

    __forceinline ~DamageCallback()
    {
        sub_0000000140069E80_Object* pObject;
        if (tTarget.nValue & 1)
        {
            pObject = reinterpret_cast<sub_0000000140069E80_Object*>(tTarget.nValue & ~1ull);
            if (!pObject)
                return;
        }
        else
            pObject = reinterpret_cast<sub_0000000140069E80_Object*>(&tTarget);
        pObject->Destroy(0);
        sub_000000014005F1C0(&tTarget);
    }
};
struct Damage_1403991D0
{
    char unk0x00[0x40];
    DamageList tList;                       // 0x40
    char unk0x58[0x100];
    DamageCallback tCallback;               // 0x158

    Damage_1403991D0(const Damage_1403991D0& other);   // 0x00000001403991D0
};
void MISSMODE_SetDamageFlags(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pDefender, Damage_1403991D0* pDamage);   // 0x0000000140401460
// iblis: differs the fourth argument is set at this call (r9 is the damage)

struct Params_1403AEB70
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

struct UnitView_14039C890
{
    D2UnitStrc** pData;
    unsigned long long nSize;

    UnitView_14039C890(D2UnitStrc** p, unsigned long long n) : pData(p), nSize(n) {}
    D2UnitStrc** begin() const { return pData; }
    D2UnitStrc** end() const { return pData + nSize; }
};

struct UnitArray_14039C890
{
    D2UnitStrc** pData;                     // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    UnitArray_14039C890() : pData(nullptr), nSize(0), nCapacity(0) {}
    D2UnitStrc** begin() const { return pData; }
    D2UnitStrc** end() const { return pData + nSize; }
    __forceinline ~UnitArray_14039C890()
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

// The search for the units around a point, and what it found.
struct Event_1403AEB70
{
    UnitArray_14039C890 tUnits;             // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x18
    void* p20;                              // 0x20
    Params_1403AEB70* pParams;              // 0x28
    int n30;                                // 0x30
    int nFirst;                             // 0x34
    int nSecond;                            // 0x38
    int nThird;                             // 0x3C
};
struct D2UnitFindDataStrc;
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(unsigned char bFlag, D2UnitFindDataStrc* pUnitFindData);   // 0x00000001402DFEC0

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

// A missile hits everything its owner may attack around a point, each with a copy of the damage. True when something was hit.
// 0x000000014039C890
int SUNITDMG_SetMissileDamageFlagsForNearbyUnits(D2GameStrc* pGame, D2UnitStrc* pMissile, int nX, int nY, int nSize, const Damage_1403991D0* pDamage, int nArg7, int nArg8, int nArg9, int nFlags)
{
    D2ActiveRoomStrc* pMissileRoom = UNITS_GetRoom(pMissile);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(pMissileRoom, nX, nY);
    Params_1403AEB70 tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.nType = nFlags ? nFlags : 0x583;
    tParams.nFirst = nX;
    tParams.nSecond = nY;
    tParams.nThird = nSize;
    Event_1403AEB70 tEvent = {};
    tEvent.pRoom = pRoom;
    tEvent.p20 = nullptr;
    tEvent.pParams = &tParams;
    tEvent.n30 = 0;
    tEvent.nFirst = nX;
    tEvent.nSecond = nY;
    tEvent.nThird = nSize;
    UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(pGame->nItemsTxtVersion, reinterpret_cast<D2UnitFindDataStrc*>(&tEvent));
    int bHit = 0;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 0;
    D2UnitStrc* pMaster = SUNIT_GetOwner(pGame, pOwner);
    for (D2UnitStrc* pUnit : UnitView_14039C890(tEvent.tUnits.pData, tEvent.tUnits.nSize))
    {
        if (pMaster != pUnit && pOwner != pUnit && sub_0000000140379B10(pGame, pOwner, pUnit, true) && sub_00000001402948B0(nX, nY, pUnit, 0x805))
        {
            Damage_1403991D0 tDamage(*pDamage);
            MISSMODE_SetDamageFlags(pGame, pMissile, pUnit, &tDamage);
            bHit = 1;
        }
    }
    return bHit;
}

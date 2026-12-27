// The Debug build's source for this function (Iblis-2R-Debug 0x140BF41B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
namespace dbg_140860C00 {
struct D2SkillsTxt;
struct Object_140860C00;
struct Object_140860C00
{
    char _unk0x00[0x1B8];
    int a1B8[1];
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }

static __forceinline int sub_0000000140860C00(unsigned char nArg1, int nArg2, int nArg3)
{
    Object_140860C00* pLocal1 = (Object_140860C00*)Call_sub_0000000140067390(nArg1, nArg2);
    if (!pLocal1)
    {
        return 0;
    }
    if (nArg3 <= 0)
    {
        return 0;
    }
    return pLocal1->a1B8[0] + (nArg3 - 1) * pLocal1->a1B8[1];
}

}
#define BC_ASSERT(...) ((void)0)
struct Object_140AE6180;
struct ROOM;
struct UNIT;
struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char gameVersion;              // 0x106
    char _unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct IAllocator_140369880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct UnitView_140369880
{
    UNIT** pData;
    unsigned long long nSize;

    UnitView_140369880(UNIT** p, unsigned long long n) : pData(p), nSize(n) {}
    UNIT** begin() const { return pData; }
    UNIT** end() const { return pData + nSize; }
};
struct D2RoomSearchStrc
{
    UNIT** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    D2RoomSearchStrc() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~D2RoomSearchStrc()
    {
        if (nCapacity >= 0)
            ((IAllocator_140369880*)sub_0000000140B3AC60())->Free(pData);
    }
};
struct D2UnitFilterStrc
{
    int dwFlags;                            // 0x00
    void* p08;                              // 0x08
    UNIT* hUnit;                            // 0x10
    void* p18;                              // 0x18
    int nX;                                 // 0x20
    int nY;                                 // 0x24
    int nRange;                             // 0x28
    void* ap30[5];                          // 0x30
};
struct D2RoomSearchArgsStrc
{
    ROOM* hRoom;                            // 0x00
    void* p08;                              // 0x08
    D2UnitFilterStrc* ptFilter;             // 0x10
    int n18;                                // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nRange;                             // 0x24
};
struct D2RoomSearchAllStrc
{
    D2RoomSearchStrc tFound;                // 0x00
    D2RoomSearchArgsStrc tArgs;             // 0x18
};
typedef void (*AreaFunction)(D2GameStrc*, UNIT*, UNIT*, int, void*);
struct D2AreaEffectStrc
{
    int dwFlags;                            // 0x00
    UNIT* hUnit;                            // 0x08
    int nSkillId;                           // 0x10
    int nX;                                 // 0x14
    int nY;                                 // 0x18
    int nRange;                             // 0x1C
    int nSkillLevel;                        // 0x20
    void* pArgs;                            // 0x28
    AreaFunction pfnAreaAffect;             // 0x30
};

static __forceinline int sub_0000000140860C00(unsigned char a0, int a1, int a2) { return dbg_140860C00::sub_0000000140860C00((unsigned char)a0, a1, a2); }
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*, int, int);   // 0x0000000140255D60
static __forceinline ROOM* Call_COLLISION_GetRoomBySubTileCoordinates(ROOM* a0, int a1, int a2) { return (ROOM*)COLLISION_GetRoomBySubTileCoordinates((D2ActiveRoomStrc*)a0, a1, a2); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }
struct D2UnitFindDataStrc;
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) int UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(unsigned char, D2UnitFindDataStrc*);   // 0x0000000140295F50
static __forceinline int Call_UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(unsigned char a0, Object_140AE6180* a1) { return (int)UNITFINDS_FindAllMatchingUnitsInNeighboredRooms((unsigned char)a0, (D2UnitFindDataStrc*)a1); }

// 0x0000000140369880
void sub_0000000140369880(D2GameStrc* ptGame, D2AreaEffectStrc* ptEffect)
{
    D2_ASSERT(ptEffect);
    D2_ASSERT(ptEffect->pfnAreaAffect);
    int nRange;
    if (ptEffect->nRange)
        nRange = ptEffect->nRange;
    else
        nRange = sub_0000000140860C00(ptGame->gameVersion, ptEffect->nSkillId, ptEffect->nSkillLevel);
    D2UnitFilterStrc tFilter = {};
    tFilter.dwFlags = ptEffect->dwFlags;
    tFilter.hUnit = ptEffect->hUnit;
    tFilter.nX = ptEffect->nX;
    tFilter.nY = ptEffect->nY;
    tFilter.nRange = nRange;
    ROOM* hRoom = Call_COLLISION_GetRoomBySubTileCoordinates(Call_UNITS_GetRoom(ptEffect->hUnit), ptEffect->nX, ptEffect->nY);
    if (!hRoom)
        return;
    D2RoomSearchAllStrc tSearch = {};
    tSearch.tArgs.hRoom = hRoom;
    tSearch.tArgs.p08 = nullptr;
    tSearch.tArgs.ptFilter = &tFilter;
    tSearch.tArgs.n18 = 0;
    tSearch.tArgs.nX = ptEffect->nX;
    tSearch.tArgs.nY = ptEffect->nY;
    tSearch.tArgs.nRange = nRange;
    tSearch.tArgs.n18 = ptEffect->dwFlags;
    Call_UNITFINDS_FindAllMatchingUnitsInNeighboredRooms(ptGame->gameVersion, (Object_140AE6180*)&tSearch);
    for (UNIT* hFound : UnitView_140369880(tSearch.tFound.pData, tSearch.tFound.nSize))
        ptEffect->pfnAreaAffect(ptGame, ptEffect->hUnit, hFound, ptEffect->nSkillLevel, ptEffect->pArgs);
}

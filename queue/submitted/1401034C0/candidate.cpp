#include <assert.h>
#include <cstring>
#include "D2Assert.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1400C5F30
{

typedef unsigned char uint8_t;

struct Record_1400C5F30
{
    char aData[0x1CC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1120];
    Record_1400C5F30* pRecords_1368;                    // 0x1158
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001400C5F30
static __declspec(noinline) Record_1400C5F30* sub_00000001400C5F30(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_1368)
            return &pDataTables->pRecords_1368[nId];
    }
    return nullptr;
}

template<class A0, class A1> __forceinline Record_1400C5F30* Call(A0&& a0, A1&& a1)
{
    return sub_00000001400C5F30((uint8_t)a0, (int)a1);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140067390
{

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char aData[0x2EC];
};

struct D2DataTablesStrc
{
    char unk0x00[0x11B0];
    Record_1401B7560* pRecords_11E8;                    // 0x11E8
    unsigned long long nRecords_11F0;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x0000000140067390
static __declspec(noinline) Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_11F0)
            return &pDataTables->pRecords_11E8[nId];
    }
    return nullptr;
}

template<class A0, class A1> __forceinline Record_1401B7560* Call(A0&& a0, A1&& a1)
{
    return sub_0000000140067390((uint8_t)a0, (int)a1);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140067500
{

struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// The second set of tables, which holds the units that the client makes for itself.
inline Unit* GetOtherUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType + 6], nUnitId & 0x7F, nUnitId, nUnitType);
}
// iblis: differs this caller returns the unit the lookup finds; the other caller ignores the result

struct Unit_140067500
{
    char aUnk00[0xE8];
    int nTargetType;        // 0xE8
    int nTargetId;          // 0xEC
    char aUnkF0[0x38];
    unsigned int dwFlags;   // 0x128
};

// Returns the unit's target when its flag 0x400 is set: type 3 goes through the first lookup, the rest through the other.
// 0x0000000140067500
static __declspec(noinline) Unit* sub_0000000140067500(Unit_140067500* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwFlags & 0x400)
    {
        if (pUnit->nTargetType == 3)
            return GetOtherUnit_140067470(pUnit->nTargetId, pUnit->nTargetType);
        return GetUnit_140067470(pUnit->nTargetId, pUnit->nTargetType);
    }
    return nullptr;
}

template<class A0> __forceinline Unit* Call(A0&& a0)
{
    return sub_0000000140067500((Unit_140067500*)a0);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140B4DDE0
{

struct ListLink_140B4DDE0
{
    ListLink_140B4DDE0* pNext;              // 0x00
    ListLink_140B4DDE0* pPrev;              // 0x08
    char unk0x10[0x20 - 0x10];
    unsigned int nPriority;                 // 0x20
};

struct List_140B4DDE0
{
    char unk0x00[0x18];
    ListLink_140B4DDE0 tHead;               // 0x18
    char unk0x40[0x88 - 0x40];
    int nFree;                              // 0x88
    int nUsed;                              // 0x8C
};

__forceinline void Relink(ListLink_140B4DDE0* pLink, ListLink_140B4DDE0* pHead)
{
    pLink->pPrev->pNext = pLink->pNext;
    pLink->pNext->pPrev = pLink->pPrev;
    pLink->pPrev = pLink;
    pLink->pNext = pLink;
    pLink->pPrev = pHead->pPrev;
    pLink->pNext = pHead;
    pHead->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
}

ListLink_140B4DDE0* sub_0000000140B4DE70(void* pList, char* pObject);   // 0x0000000140B4DE70

// Takes pObject's link out of the free set and, when it is urgent or ranks before the first queued link, queues it last.
// 0x0000000140B4DDE0
static __declspec(noinline) void sub_0000000140B4DDE0(void* pList, char* pObject)
{
    List_140B4DDE0* pThis = (List_140B4DDE0*)pList;
    ListLink_140B4DDE0* pLink = sub_0000000140B4DE70(pList, pObject);
    ++pThis->nUsed;
    --pThis->nFree;
    if (!pLink)
    {
        return;
    }

    ListLink_140B4DDE0* pHead = &pThis->tHead;
    if (pLink->nPriority == 1)
    {
        Relink(pLink, pHead);
        return;
    }
    auto vVal = pHead->pNext;
    ListLink_140B4DDE0* pFirst = vVal == pHead ? nullptr : vVal;
    if (pFirst && pLink != pFirst && pLink->nPriority < pFirst->nPriority)
    {
        Relink(pLink, pHead);
    }
}

template<class A0, class A1> __forceinline void Call(A0&& a0, A1&& a1)
{
    sub_0000000140B4DDE0((void*)a0, (char*)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140627800) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.


namespace dbg_1409E8C20 {
#define _wassert(...) ((void)0)

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C20(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionX >> 16);
}
#undef _wassert
}
namespace dbg_140391D20 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                  // +0x10
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }

static __forceinline int UnitGetGameX(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nX;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C20(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)0)

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C70(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionY >> 16);
}
#undef _wassert
}
namespace dbg_140391DF0 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x14];
    int nY;                                  // +0x14
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline int UnitGetGameY(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nY;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C70(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_14378F6B0 {
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);

static __forceinline void LockRead(void* pArg1)
{
    void* pLocal1 = pArg1;
    AcquireSRWLockExclusive(pLocal1);
}

}
namespace dbg_14046CFD0 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

};

struct List_140AAD6B0
{
    char unk0x00[0x18];

};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_14378F6B0::LockRead((void*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_14378F730 {
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

static __forceinline void LockRead(void* pArg1)
{
    void* pLocal1 = pArg1;
    ReleaseSRWLockExclusive(pLocal1);
}

}
namespace dbg_14046D180 {
struct Slot_140AAD6B0
{
    char unk0x00[0x28];

};

struct List_140AAD6B0
{
    char unk0x00[0x18];

};

struct Table_140AAD6B0
{
    void* unk0x00;                  // +0x00
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098

    __forceinline ~Table_140AAD6B0() noexcept { dbg_14378F730::LockRead((void*)this); }
};

struct Owner_140AAD6B0
{
    Table_140AAD6B0 tTable;

    ~Owner_140AAD6B0();
};

__forceinline Owner_140AAD6B0::~Owner_140AAD6B0()
{
}

}
namespace dbg_14046D120 {
struct Object_14046D0C0;
struct Object_14046D0C0
{
    char _unk0x00[0x98];
    unsigned char n98;                      // 0x98
};

static __forceinline void sub_000000014046CFD0(void* a0) { ((dbg_14046CFD0::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
static __forceinline void sub_000000014046D180(void* a0) { ((dbg_14046D180::Owner_140AAD6B0*)a0)->~Owner_140AAD6B0(); }
namespace _bcObjectPoolBase {
static __forceinline void Ask_sub_0000000140B4DDE0(void* a0, char* a1) { ::Known_140B4DDE0::Call(a0, a1); }
static __forceinline void Call_sub_0000000140B4DDE0(void* a0, void* a1) { Ask_sub_0000000140B4DDE0((void*)a0, (char*)a1); }
}

static __forceinline void sub_000000014046D120(Object_14046D0C0* pArg1, void* pArg2)
{
    sub_000000014046CFD0(&pArg1->n98);
    _bcObjectPoolBase::Call_sub_0000000140B4DDE0(pArg1, pArg2);
    sub_000000014046D180(&pArg1->n98);
}

}
namespace dbg_140468DB0 {
struct Object_140468DB0;
struct Object_140468DB0
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
    char _unk0x10[0x8];
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    char _unk0x20[0x10];
    int n30;                                // 0x30
    char _unk0x34[0x4];
    void* p38;                              // 0x38
};

extern char g_0000000149D46FE0[];   // 0x0000000141D22820
// iblis: differs the debug build's source gives it this type
static __forceinline void sub_000000014046D120(void* a0, void* a1) { dbg_14046D120::sub_000000014046D120((dbg_14046D120::Object_14046D0C0*)a0, (void*)a1); }
#define _wassert(...) ((void)0)

static __forceinline void sub_0000000140468DB0(Object_140468DB0* pArg1, int nArg2)
{
    (void)(nArg2 > 0 || (_wassert((wchar_t const*)L"nRadius > 0", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Draw\\dLightMap.cpp", 339), 0));
    if (nArg2 <= 0)
        return;
    nArg2 = nArg2 < 18 ? nArg2 : 18;
    Object_140468DB0* pLocal1 = pArg1;
    (void)(pLocal1 || (_wassert((wchar_t const*)L"ptLight", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Draw\\dLightMap.cpp", 346), 0));
    nArg2 = nArg2 < 18 ? nArg2 : 18;
    pLocal1->n18 = nArg2 << 3;
    pLocal1->n1C = nArg2 << 3;
    if (pLocal1->n0C == 2)
    {
        pLocal1->n30 = 0;
        if (pLocal1->p38)
            sub_000000014046D120(g_0000000149D46FE0, pLocal1->p38);
        pLocal1->p38 = nullptr;
    }
}
#undef _wassert
}
namespace dbg_14057F560 {
struct Object_1404AAC00;
struct Object_1404AAC00
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_000000014057F560(Object_1404AAC00* pArg1)
{
    pArg1->n08 = 0;
    return pArg1;
}

}
namespace dbg_14057F580 {
struct Object_14057F580;
struct Object_14057F580
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0xB];
    unsigned char n0C;                      // 0x0C
    unsigned char n0D;                      // 0x0D
    short n0E;                              // 0x0E
};

static __forceinline void* sub_000000014057F560(void* a0) { return (void*)dbg_14057F560::sub_000000014057F560((dbg_14057F560::Object_1404AAC00*)a0); }

static __forceinline void* sub_000000014057F580(Object_14057F580* pArg1)
{
    sub_000000014057F560(&pArg1->n00);
    pArg1->n0C = 0;
    pArg1->n0D = 0;
    pArg1->n0E = 0;
    return pArg1;
}

}
namespace dbg_14057F5D0 {
struct Object_14057F5D0;
struct Object_14057F5D0
{
    char _unk0x00[0x78];
    int n78;                                // 0x78
    char _unk0x7C[0x8];
    unsigned char n84;                      // 0x84
};

static __forceinline void* sub_000000014057F580(void* a0) { return (void*)dbg_14057F580::sub_000000014057F580((dbg_14057F580::Object_14057F580*)a0); }

static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* pArg1)
{
    pArg1->n78 = 0;
    sub_000000014057F580(&pArg1->n84);
    return pArg1;
}

}
namespace dbg_14063A2C0 {
struct D2SkillsTxt;
struct Object_14063A2C0;
struct Object_14063A2C0
{
    char _unk0x00[0x1B8];
    int a1B8[4];
};

struct Record_1401B7560;
static __forceinline Record_1401B7560* Ask_sub_0000000140067390(unsigned char a0, int a1) { return (Record_1401B7560*)::Known_140067390::Call(a0, a1); }
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)Ask_sub_0000000140067390((unsigned char)a0, a1); }

static __forceinline int MISSILE_GetSkillMissileRange(unsigned char nArg1, int nArg2, int nArg3)
{
    Object_14063A2C0* pLocal1 = (Object_14063A2C0*)Call_sub_0000000140067390(nArg1, nArg2);
    if (!pLocal1)
    {
        return 0;
    }
    if (nArg3 <= 0)
    {
        return 0;
    }
    return pLocal1->a1B8[2] + (nArg3 - 1) * pLocal1->a1B8[3];
}

}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    unsigned int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{ if (!hUnit) return ~0u; return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F5380 {
#define BC_ASSERT(...) ((void)0)
struct D2GfxLightStrc;
struct UNIT { unsigned char pad0000[0xA8]; D2GfxLightStrc* pLight; };
static __forceinline D2GfxLightStrc* UNITS_GetLight(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->pLight;
}
#undef BC_ASSERT
}
namespace dbg_1409F65F0 {
struct UNIT
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline int GetUnitCastId(UNIT* pArg1)
{
    if (!pArg1)
        return -1;
    return pArg1->n12C;
}

}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_140AF0030 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0030;
struct UNIT;
struct Object_140AF0030
{
    char _unk0x00[0xE];
    short n0E;                              // 0x0E
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0030* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0030(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0030* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0E;
}
#undef BC_ASSERT
}
namespace dbg_140AF0260 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0260;
struct UNIT;
struct Object_140AF0260
{
    char _unk0x00[0xC];
    short n0C;                              // 0x0C
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0260* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0260(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0260* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0C;
}
#undef BC_ASSERT
}
struct D2GfxLightStrc;
struct D2SkillsTxt;
struct Object_14057F5D0;
struct Record_1400C5F30;
struct UNIT;
struct Object_14057F5D0
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    void* p08;                              // 0x08
    char _unk0x10[0x10];
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char _unk0x2C[0x10];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char _unk0x44[0x18];
    int n5C;                                // 0x5C
    char _unk0x60[0x8];
    int n68;                                // 0x68
    char _unk0x6C[0x34];
};
struct Record_1400C5F30
{
    char _unk0x00[0x4E];
    short an4E[1];                          // 0x4E
    char _unk0x50[0x40];
    int an90[1];                            // 0x90
};

extern int g_0000000145C59570[];   // 0x0000000141630250
extern int g_0000000145C595D0[];   // 0x00000001416305B0
extern int g_0000000145C59628[];   // 0x0000000141630700
extern int g_0000000145C59640[];   // 0x00000001416303B0
struct Record_1401B7560;
static __forceinline Record_1401B7560* Ask_sub_0000000140067390(unsigned char a0, int a1) { return (Record_1401B7560*)::Known_140067390::Call(a0, a1); }
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)Ask_sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct Unit;
struct Unit_140067500;
static __forceinline Unit* Ask_sub_0000000140067500(Unit_140067500* a0) { return (Unit*)::Known_140067500::Call(a0); }
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)Ask_sub_0000000140067500((Unit_140067500*)a0); }
static __forceinline Record_1400C5F30* Ask_sub_00000001400C5F30(unsigned char a0, int a1) { return (Record_1400C5F30*)::Known_1400C5F30::Call(a0, a1); }
static __forceinline void sub_0000000140468DB0(void* a0, int a1) { dbg_140468DB0::sub_0000000140468DB0((dbg_140468DB0::Object_140468DB0*)a0, a1); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
struct D2MissileStrc;
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);   // 0x0000000140110210
static __forceinline void* Call_MISSILE_CreateClientMissile(void* a0, int a1) { return (void*)MISSILE_CreateClientMissile((D2MissileStrc*)a0, a1); }
static __forceinline int sub_000000014063A2C0(unsigned char a0, int a1, int a2) { return dbg_14063A2C0::MISSILE_GetSkillMissileRange((unsigned char)a0, a1, a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline D2GfxLightStrc* UNITS_GetLight(UNIT const* a0) { return (D2GfxLightStrc*)dbg_1409F5380::UNITS_GetLight((const dbg_1409F5380::UNIT*)a0); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }

// 0x00000001401034C0
int MISSILE_CltHitRingSubMissiles(UNIT* pArg1, void* pArg2)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    Record_1400C5F30* pLocal2 = Ask_sub_00000001400C5F30(nLocal1, UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0xEEC));
    if (!pLocal2)
        return 1;
    int nLocal3 = sub_0000000140AF0260(pArg1);
    int nLocal4 = sub_0000000140AF0030(pArg1);
    D2SkillsTxt* pLocal5 = (D2SkillsTxt*)Call_sub_0000000140067390(nLocal1, nLocal3);
    if (!pLocal5)
        return 1;
    void* pLocal6 = Call_sub_0000000140067500(pArg1);
    int nLocal7 = UnitGetGameX(pArg1);
    int nLocal8 = UnitGetGameY(pArg1);
    Object_14057F5D0 tLocal9;
    sub_000000014057F5D0(&tLocal9);
    memset(&tLocal9, 0, 152);
    tLocal9.n00 = 0x4001;
    tLocal9.p08 = pLocal6;
    tLocal9.n3C = nLocal3;
    tLocal9.n40 = nLocal4;
    tLocal9.n68 = GetUnitCastId(pArg1);
    if (pLocal2->an4E[0] >= 0)
    {
        tLocal9.n20 = pLocal2->an4E[0];
        int nLocal10 = pLocal2->an90[0];
        for (int nLocal11 = 0; nLocal11 < nLocal10; ++nLocal11)
        {
            tLocal9.n24 = nLocal7 + g_0000000145C59628[nLocal11 % 5];
            tLocal9.n28 = nLocal8 + g_0000000145C59640[nLocal11 % 5];
            Call_MISSILE_CreateClientMissile(&tLocal9, 0);
        }
    }
    if (pLocal2->an4E[1] >= 0)
    {
        tLocal9.n20 = pLocal2->an4E[1];
        tLocal9.n00 = 0x8001;
        tLocal9.n5C = sub_000000014063A2C0(nLocal1, nLocal3, nLocal4);
        tLocal9.n24 = nLocal7;
        tLocal9.n28 = nLocal8;
        UNIT* pLocal12 = (UNIT*)Call_MISSILE_CreateClientMissile(&tLocal9, 0);
        if (pLocal12)
        {
            D2GfxLightStrc* pLocal13 = UNITS_GetLight((UNIT const*)pLocal12);
            if (pLocal13)
                sub_0000000140468DB0(pLocal13, 12);
        }
    }
    tLocal9.n00 = 0xC001;
    int nLocal14 = 0;
    if (pLocal2->an4E[2] >= 0)
    {
        tLocal9.n20 = pLocal2->an4E[2];
        int nLocal15 = pLocal2->an90[1];
        nLocal14 = nLocal15;
        for (int nLocal16 = 0; nLocal16 < nLocal15; ++nLocal16)
        {
            tLocal9.n24 = nLocal7 + g_0000000145C59570[nLocal16 % 18];
            tLocal9.n28 = nLocal8 + g_0000000145C595D0[nLocal16 % 18];
            Call_MISSILE_CreateClientMissile(&tLocal9, 0);
        }
    }
    if (pLocal2->an4E[3] >= 0)
    {
        tLocal9.n20 = pLocal2->an4E[3];
        int nLocal17 = pLocal2->an90[2];
        for (int nLocal18 = nLocal14; nLocal18 < nLocal17 + nLocal14; ++nLocal18)
        {
            tLocal9.n24 = nLocal7 + g_0000000145C59570[nLocal18 % 18];
            tLocal9.n28 = nLocal8 + g_0000000145C595D0[nLocal18 % 18];
            Call_MISSILE_CreateClientMissile(&tLocal9, 0);
        }
    }
    return 1;
}

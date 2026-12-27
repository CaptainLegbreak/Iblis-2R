#include "D2Assert.h"
#include <new>
#include <cstring>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14020D7D0
{

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The stats of a list; the top bit marks storage that isn't its own.
struct ArrayBase
{
};
struct Array : ArrayBase
{
    void* data;                             // 0x00
    unsigned long long count;               // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long bInline : 1;

    Array() : data(nullptr), count(0), capacity(0), bInline(0) {}
    ~Array()
    {
        if (!bInline)
            sub_0000000140B3AC60()->Free(data);
    }
    Array& operator=(const Array& other);
};

struct Bounds
{
    void* p00;
    unsigned long long n08, n10;
};

struct Stats48
{
    Bounds bounds = {};                     // 0x00
    int field60 = 0;                        // 0x18
};

// A list node.
struct Pair
{
    void* p0;
    void* p8;
    Pair() : p0(nullptr), p8(nullptr) {}
};

struct StatListStrc_14020D7D0
{
    void* unit = nullptr;                   // 0x00
    int a, b;                               // 0x08
    int c, d, e;                            // 0x10
    int f;                                  // 0x1C
    int g;                                  // 0x20
    float h;                                // 0x24
    int i, j;                               // 0x28
    Array stats;                            // 0x30
    Stats48 m48;                            // 0x48
    unsigned long long f68 = 0;
    Pair f70;                               // 0x70
    unsigned long long f80, f88;            // 0x80

    StatListStrc_14020D7D0& operator=(const StatListStrc_14020D7D0& other);   // 0x000000014020D930
};

struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D25A00;   // 0x0000000141D25A00
// iblis: differs the pool under the type that the allocator 0x140B4DC60 takes
struct Lock;
extern Lock g_0000000141D25A98;   // 0x0000000141D25A98
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

// The image stores the temporary with aligned moves and the pool block with unaligned ones; the wrapper says so.
struct alignas(16) Aligned
{
    StatListStrc_14020D7D0 tList;
};

// Allocates a stat list from its pool, resets it and sets its flags, owner and state.
// 0x000000014020D7D0
static __declspec(noinline) StatListStrc_14020D7D0* sub_000000014020D7D0(int nArg1, int nArg2, int nArg3, int nArg4)
{
    AcquireSRWLockExclusive(&g_0000000141D25A98);
    void* pMemory = sub_0000000140B4DC60(&g_0000000141D25A00);
    ReleaseSRWLockExclusive(&g_0000000141D25A98);
    StatListStrc_14020D7D0* pList = new (pMemory) StatListStrc_14020D7D0();
    *pList = Aligned{}.tList;
    pList->a = nArg3;
    pList->b = nArg4;
    pList->f = nArg1;
    pList->h = (float)nArg2;
    pList->c = -1;
    pList->d = -1;
    pList->e = -1;
    return pList;
}

template<class A0, class A1, class A2, class A3> __forceinline StatListStrc_14020D7D0* Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3)
{
    return sub_000000014020D7D0((int)a0, (int)a1, (int)a2, (int)a3);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140180910
{

// Returns record nIndex (0x44 bytes each) of the table for data version 1 to 3, or null when the index is out of range;
// asserts on any other version.


struct Record_140180910
{
    char aData[0x44];
};
struct Table_140180910
{
    char aUnk000[0x290];
    Record_140180910* pRecords;                 // 0x2C8
    unsigned long long nRecords;                // 0x2D0
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// 0x0000000140180910
static __declspec(noinline) Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nIndex < 0)
        return nullptr;
    Table_140180910* pTable = (Table_140180910*)g_aDataTables[nVersion].pDataTables;
    if ((unsigned long long)nIndex >= pTable->nRecords)
        return nullptr;
    return &pTable->pRecords[nIndex];
}

template<class A0, class A1> __forceinline Record_140180910* Call(A0&& a0, A1&& a1)
{
    return sub_0000000140180910((unsigned char)a0, (int)a1);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140262540
{

struct D2UnitStrc {
    unsigned char reserved[0x124];
    unsigned dwFlagEx;
    unsigned char padding[0x28];
    D2UnitStrc* nextUpdate;
};
struct D2ActiveRoomStrc {
    unsigned char reserved[0x30];
    D2UnitStrc* updateHead;
    unsigned char padding[0x10];
    int* dirty;
    unsigned char tail[4];
    unsigned flags;
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0

// 0x140262540
static __declspec(noinline) void sub_0000000140262540(D2UnitStrc* unit)
{
    D2_ASSERT(unit);
    D2ActiveRoomStrc* room = UNITS_GetRoom(unit);
    if (!room || (room->flags & 4) || (unit->dwFlagEx & 0x2000)) return;
    unit->dwFlagEx |= 0x2000;
    *room->dirty = 1;
    D2UnitStrc** head = &room->updateHead;
    D2_ASSERT(head);
    unit->nextUpdate = *head;
    *head = unit;
}

template<class A0> __forceinline void Call(A0&& a0)
{
    sub_0000000140262540((D2UnitStrc*)a0);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14020E3E0
{

struct Entry_14020B870 {unsigned packed;int value;};typedef Entry_14020B870 Stat;typedef Entry_14020B870 Entry;
struct Table_14020B870 {Entry* data;unsigned long long size;};typedef Table_14020B870 StatArray;typedef Table_14020B870 Array;
struct StatList {char pad00[8];int ownerType;char pad0C[0x10];int flags;char pad20[0x10];StatArray stats;};typedef StatList List;
Entry_14020B870* sub_000000014020B870(Table_14020B870*,int); // 0x000000014020B870
Entry_14020B870* sub_000000014020B8F0(Table_14020B870* array,int key);   // 0x000000014020B8F0
void sub_000000014020D0C0(unsigned char,StatList*,unsigned,int,void*); // 0x000000014020D0C0
void sub_000000014020BA40(unsigned char,List*,unsigned); // 0x000000014020BA40
inline void ShiftStats(Stat* first,Stat* last,Stat* destination){memcpy(destination,first,(last-first)*sizeof(Stat));}
inline void Remove(StatArray* a,Stat* p){auto index=p-a->data;auto at=a->data+index;ShiftStats(at+1,a->data+a->size,at);--a->size;}
// STATLIST_SetBaseStat-like retail setter, sharing verified range-erasure helpers.
// 0x000000014020E3E0
static __declspec(noinline) int STATLIST_SetStatValue(unsigned char version,StatList* p,int stat,int value,unsigned short layer){if(!p)return 0;unsigned packed=(stat<<16)+layer;auto found=sub_000000014020B870(&p->stats,packed);if(!found){if(!value)return 0;found=((Entry*)sub_000000014020B8F0((Table_14020B870*)&p->stats, packed));}int delta=value-found->value;if(!delta)return 0;if(!value)Remove(&p->stats,found);else found->value=value;sub_000000014020D0C0(version,p,packed,delta,nullptr);if(p->flags<0&&p->ownerType==0)sub_000000014020BA40(version,p,packed);return 1;}

template<class A0, class A1, class A2, class A3, class A4> __forceinline int Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3, A4&& a4)
{
    return STATLIST_SetStatValue((unsigned char)a0, (StatList*)a1, (int)a2, (int)a3, (unsigned short)a4);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1400DD5D0
{

typedef unsigned char uint8_t;

struct StatRecord
{
    char aData[0x144];
};

struct D2DataTablesStrc
{
    char unk0x00[0x1258];
    StatRecord* pRecords_1368;                    // 0x1290
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x00000001400DD5D0
static __declspec(noinline) StatRecord* sub_00000001400DD5D0(uint8_t nVersion, int nId)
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

template<class A0, class A1> __forceinline StatRecord* Call(A0&& a0, A1&& a1)
{
    return sub_00000001400DD5D0((uint8_t)a0, (int)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1409D8F40) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17

namespace dbg_140919B40 {
#define BC_ASSERT(...) ((void)0)
struct Object_140919B40;
struct Object_140919B40_1;
struct Object_140919B40_1
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_140919B40_1* p68;                // 0x68
};
struct Object_140919B40
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_140919B40* p68;                  // 0x68
    char _unk0x70[0x20];
    Object_140919B40* p90;                  // 0x90
    Object_140919B40_1* p98;                // 0x98
};

static __forceinline void* sub_0000000140919B40(Object_140919B40* pArg1, int dwState)
{
    if (!pArg1)
        return nullptr;
    D2_ASSERT(dwState);
    if (dwState == 0)
        return nullptr;
    if (pArg1->n1C & 0x80000000)
    {
        Object_140919B40* pLocal1 = pArg1;
        pLocal1 = pLocal1->p90;
        while (pLocal1)
        {
            if (pLocal1->n20 == dwState)
                return pLocal1;
            pLocal1 = pLocal1->p68;
        }
    }
    if (!(pArg1->n1C & 0x80000000))
        return nullptr;
    Object_140919B40_1* pLocal2 = pArg1->p98;
    while (pLocal2)
    {
        if (pLocal2->n20 == dwState)
            return pLocal2;
        pLocal2 = pLocal2->p68;
    }
    return nullptr;
}
#undef BC_ASSERT
}
namespace dbg_1409F4E40 {
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;

struct UNIT
{
    unsigned char pad0[0x88];
    D2StatListExStrc* pStatListEx;
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->pStatListEx;
}
#undef BC_ASSERT
}
namespace dbg_140911C30 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2UnitStrc;
struct UNIT;
struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
};

static __forceinline void* sub_0000000140919B40(void* a0, int a1) { return (void*)dbg_140919B40::sub_0000000140919B40((dbg_140919B40::Object_140919B40*)a0, a1); }
static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

static __forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* hUnit, int nArg2)
{
    D2_ASSERT(hUnit);
    D2StatListExStrc* pLocal1 = UNITS_GetStatListEx((UNIT*)hUnit);
    if (!pLocal1)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->n1C & 0x80000000, "((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))");
    if (!(pLocal1->n1C & 0x80000000))
        return nullptr;
    return (D2StatListStrc*)sub_0000000140919B40(pLocal1, nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140914A40 {
struct Object_140914A40;
struct Object_140914A40
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
};

static __forceinline void sub_0000000140914A40(Object_140914A40* pArg1, int nArg2)
{
    if (!pArg1)
        return;
    Object_140914A40* pLocal1 = pArg1;
    pLocal1->n20 = nArg2;
}

}
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14091C6D0 {
static __forceinline void sub_000000014091C6D0(void*** pArg1, void* pArg2, unsigned char nArg3)
{
    *pArg1 = &(*pArg1)[(long long)pArg2];
}

}
namespace dbg_14091D260 {
static __forceinline void sub_000000014091C6D0(void* a0, void* a1, unsigned char a2) { dbg_14091C6D0::sub_000000014091C6D0((void***)a0, (void*)a1, (unsigned char)a2); }

static __forceinline void sub_000000014091D260(void* pArg1, void* pArg2)
{
    unsigned char nLocal1 = 0;
    sub_000000014091C6D0(pArg1, pArg2, nLocal1);
}

}
namespace dbg_14091DC20 {
static __forceinline void sub_000000014091D260(void* a0, void* a1) { dbg_14091D260::sub_000000014091D260((void*)a0, (void*)a1); }

static __forceinline void* sub_000000014091DC20(void* pArg1, void* pArg2)
{
    sub_000000014091D260(&pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_1409226C0 {
static __forceinline long long sub_00000001409226C0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140923AA0 {
static __forceinline long long sub_0000000140923AA0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_1409156D0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1409156D0;
struct Object_1409156D0_1;
struct Object_1409156D0_2;
struct Object_1409156D0
{
    char _unk0x00[0x30];
    unsigned char n30;                  // 0x30
};
struct Object_1409156D0_1
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
};
struct Object_1409156D0_2
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_000000014091DC20(void* a0, void* a1) { return (void*)dbg_14091DC20::sub_000000014091DC20((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001409226C0(void* a0) { return (void*)(unsigned long long)dbg_1409226C0::sub_00000001409226C0((char*)a0); }
static __forceinline void* sub_0000000140923AA0(void* a0) { return (void*)(unsigned long long)dbg_140923AA0::sub_0000000140923AA0((char*)a0); }

static __forceinline int StatsGetStatsInList(void* pArg1, Object_1409156D0_2* ptBuf, int nArg3)
{
    D2_ASSERT(ptBuf);
    if (!pArg1)
    {
        return 0;
    }
    Object_1409156D0* pLocal1 = (Object_1409156D0*)pArg1;
    BC_ASSERT_TEXT(sub_0000000140923AA0(&pLocal1->n30) < (void*)(long long)nArg3, "ptStats->tBase.size() < size_t(nMaxLen)");
    void* pLocal2 = sub_0000000140923AA0(&pLocal1->n30) < (void*)(long long)nArg3 ? (void*)sub_0000000140923AA0(&pLocal1->n30) : (void*)(long long)nArg3;
    Object_1409156D0_1* pLocal3 = (Object_1409156D0_1*)sub_00000001409226C0(&pLocal1->n30);
    void* pLocal4 = sub_000000014091DC20(pLocal3, pLocal2);
    for (; pLocal3 != pLocal4; pLocal3 = (Object_1409156D0_1*)(&pLocal3->n08))
    {
        ptBuf->n00 = pLocal3->n00;
        ptBuf->n04 = pLocal3->n04;
        ptBuf = (Object_1409156D0_2*)(&ptBuf->n08);
    }
    return sub_0000000140382210(pLocal2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140915990 {
struct Object_140915990;
struct Object_140915990
{
    char _unk0x00[0x88];
    void* p88;                              // 0x88
};

static __forceinline void sub_0000000140915990(Object_140915990* pArg1, void* pArg2)
{
    if (!pArg1)
        return;
    Object_140915990* pLocal1 = pArg1;
    pLocal1->p88 = pArg2;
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
namespace dbg_140917570 {
struct Object_140917570;
struct Object_140917570_1;
struct Object_140917570_2;
struct UNIT;
struct Object_140917570_2
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0x80];
    UNIT* pA0;                              // 0xA0
};
struct Object_140917570_1
{
    char _unk0x00[0x4];
    unsigned char an04[1];                  // 0x04
    char _unk0x05[0xF];
    unsigned char n14;                      // 0x14
    char _unk0x15[0x13];
    int n28;                                // 0x28
};
struct Object_140917570
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140917570(Object_140917570_2* pArg1, Object_140917570* pArg2, Object_140917570_1* pArg3)
{
    int nLocal1 = pArg2->n04;
    if (pArg3 && pArg3->an04[1] & 0x2 && pArg1->n1C & 0x80000000)
    {
        Object_140917570_2* pLocal2 = pArg1;
        if ((!UnitGetType(pLocal2->pA0) || UnitGetType(pLocal2->pA0) == 1) && nLocal1 < pArg3->n28)
            nLocal1 = pArg3->n28 << pArg3->n14;
    }
    return nLocal1;
}

}
namespace dbg_140916320 {
struct Object_140917570;
struct Object_140917570_1;
struct Object_140917570_2;
struct Object_140916320;
struct Object_140916320
{
    int n00;                            // 0x00
};

struct StatRecord;
static __forceinline StatRecord* Ask_sub_00000001400DD5D0(unsigned char a0, int a1) { return (StatRecord*)::Known_1400DD5D0::Call(a0, a1); }
static __forceinline void* Call_sub_00000001400DD5D0(unsigned char a0, int a1) { return (void*)Ask_sub_00000001400DD5D0((unsigned char)a0, a1); }
static __forceinline int sub_0000000140917570(Object_140917570_2* a0, Object_140917570* a1, Object_140917570_1* a2) { return dbg_140917570::sub_0000000140917570((dbg_140917570::Object_140917570_2*)a0, (dbg_140917570::Object_140917570*)a1, (dbg_140917570::Object_140917570_1*)a2); }

static __forceinline int sub_0000000140916320(unsigned char nArg1, void* pArg2, Object_140916320* pArg3)
{
    void* pLocal1 = Call_sub_00000001400DD5D0(nArg1, pArg3->n00 >> 16 & 0xFFFF);
    if (!pLocal1)
    {
        return 0;
    }
    return sub_0000000140917570((Object_140917570_2*)pArg2, (Object_140917570*)pArg3, (Object_140917570_1*)pLocal1);
}

}
namespace dbg_1405780A0 {
static __forceinline long long sub_00000001405780A0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_140573F50 {
struct D2DataTablesStrc;
struct Object_140573F50;
struct Object_140573F50
{
    char _unk0x00[0x290];
    unsigned char n290;                     // 0x290
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001405780A0(void* a0) { return (void*)(unsigned long long)dbg_1405780A0::sub_00000001405780A0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumStates(unsigned char nArg1)
{
    return sub_0000000140382210(sub_00000001405780A0(&((Object_140573F50*)DATATBLS_GetDataTables(nArg1))->n290));
}

}
namespace dbg_140913DE0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct UNIT;
struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    char _unk0x20[0xAD0];
    unsigned char nAF0;                     // 0xAF0
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

static __forceinline void* sub_0000000140913DE0(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return nullptr;
    D2StatListExStrc* pLocal1 = UNITS_GetStatListEx(hUnit);
    if (!pLocal1)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->n1C & 0x80000000, "((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))");
    if (!(pLocal1->n1C & 0x80000000))
        return nullptr;
    return &pLocal1->nAF0;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409D4040 {
struct D2DataTablesStrc;
struct Object_1409D4040;
struct Object_1409D4040_1;
struct Object_1409D4040
{
    char _unk0x00[0x1F];
    unsigned char n1F;                  // 0x1F
};
struct Object_1409D4040_1
{
    char _unk0x00[0x290];
    unsigned char n290;                 // 0x290
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001405780A0(void* a0) { return (void*)(unsigned long long)dbg_1405780A0::sub_00000001405780A0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumStateBlocks(unsigned char nArg1)
{
    return sub_0000000140382210((void*)((unsigned long long)(&((Object_1409D4040*)sub_00000001405780A0(&((Object_1409D4040_1*)DATATBLS_GetDataTables(nArg1))->n290))->n1F) / 32));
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
namespace dbg_1409D33A0 {
struct UNIT;

static __forceinline void* sub_0000000140913DE0(void* a0) { return (void*)dbg_140913DE0::sub_0000000140913DE0((dbg_140913DE0::UNIT*)a0); }
static __forceinline int DataTablesGetNumStateBlocks(unsigned char a0) { return dbg_1409D4040::DataTablesGetNumStateBlocks((unsigned char)a0); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }

static __forceinline int sub_00000001409D33A0(UNIT* pArg1, int* pArg2)
{
    int* pLocal1 = (int*)sub_0000000140913DE0(pArg1);
    if (!pLocal1)
        return 0;
    for (int nLocal2 = 0; nLocal2 < DataTablesGetNumStateBlocks(UnitGetGameVersion((UNIT const*)pArg1)); ++nLocal2)
    {
        if (pLocal1[nLocal2] & pArg2[nLocal2])
            return 1;
    }
    return 0;
}

}
namespace dbg_1409D3170 {
#define BC_ASSERT(...) ((void)0)
enum
{
    NUM_STATEFLAGS = 43,
};
struct D2DataTablesStrc;
struct UNIT;
struct D2DataTablesStrc
{
    char _unk0x00[0x2C8];
    void* ap2C8[1];                         // 0x2C8
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int sub_00000001409D33A0(void* a0, void* a1) { return dbg_1409D33A0::sub_00000001409D33A0((dbg_1409D33A0::UNIT*)a0, (int*)a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }

static __forceinline int sub_00000001409D3170(UNIT* hUnit, int nStateFlag)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    D2_ASSERT(nStateFlag > 0 && nStateFlag < NUM_STATEFLAGS);
    if (nStateFlag < 0 || nStateFlag >= 43)
        return 0;
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(UnitGetGameVersion((UNIT const*)hUnit));
    return sub_00000001409D33A0(hUnit, pLocal1->ap2C8[nStateFlag]);
}
#undef BC_ASSERT
}
namespace dbg_1409F3AA0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline void UNITS_SetFlag(UNIT* hUnit, int nFlag, int bSet)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return;
    }

    if (bSet)
    {
        hUnit->dwFlags |= nFlag;
    }
    else
    {
        hUnit->dwFlags &= ~nFlag;
    }
}
#undef BC_ASSERT
}
namespace dbg_140913940 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct UNIT;
struct Object_140913940;
struct Object_140913940_1;
struct Object_140913940_2;
struct Object_140913940_3;
struct Object_140913940
{
    char _unk0x00[0x1C];
    int n1C;                            // 0x1C
    char _unk0x20[0xAD0];
    int aAF0[1];
};
struct Object_140913940_1
{
    int _unk0x00[1];
};
struct Object_140913940_2
{
    int n00;                            // 0x00
};
struct Object_140913940_3
{
    char _unk0x00[0x10];
    unsigned char a10[1];
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
extern char g_00000001460164C0[];
static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
struct Record_140180910;
static __forceinline Record_140180910* Ask_sub_0000000140180910(unsigned char a0, int a1) { return (Record_140180910*)::Known_140180910::Call(a0, a1); }
static __forceinline void* Call_sub_0000000140180910(unsigned char a0, int a1) { return (void*)Ask_sub_0000000140180910((unsigned char)a0, a1); }
static __forceinline int sub_00000001409D3170(UNIT* a0, int a1) { return dbg_1409D3170::sub_00000001409D3170((dbg_1409D3170::UNIT*)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline void UNITS_SetFlag(UNIT* a0, int a1, int a2) { dbg_1409F3AA0::UNITS_SetFlag((dbg_1409F3AA0::UNIT*)a0, a1, a2); }
static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

static __forceinline void sub_0000000140913940(void* hUnit, int nState, int nArg3)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
    {
        return;
    }
    Object_140913940* pLocal1 = (Object_140913940*)UNITS_GetStatListEx((UNIT*)hUnit);
    if (!pLocal1)
    {
        return;
    }
    D2_ASSERT(nState);
    BC_ASSERT_TEXT(pLocal1->n1C & 0x80000000, "((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))");
    if (!(pLocal1->n1C & 0x80000000))
    {
        return;
    }
    D2_ASSERT(nState >= 0 && nState < 511);
    if (nState < 0 || nState >= 511)
    {
        return;
    }
    int nLocal2 = pLocal1->aAF0[nState >> 5] & ((int*)((unsigned int*)g_dwBitMasks))[nState & 31];
    if (nArg3)
    {
        pLocal1->aAF0[nState >> 5] |= ((int*)((unsigned int*)g_dwBitMasks))[nState & 31];
    }
    else
    {
        pLocal1->aAF0[nState >> 5] &= ((int*)g_00000001460164C0)[nState & 31];
    }
    if ((!nLocal2 && nArg3) || (nLocal2 && !nArg3))
    {
        unsigned char nLocal3 = UnitGetGameVersion((UNIT const*)hUnit);
        int nLocal4 = ((int*)((unsigned int*)g_dwBitMasks))[nState & 31];
        Object_140913940_2* pLocal5 = (Object_140913940_2*)((int*)(&pLocal1->aAF0[(DataTablesGetNumStates(nLocal3) + 31) / 32]) + (nState >> 5));
        int nLocal6 = pLocal5->n00;
        pLocal5->n00 = nLocal6 | nLocal4;
        Object_140913940_3* pLocal7 = (Object_140913940_3*)Call_sub_0000000140180910(nLocal3, nState);
        if (!pLocal7)
        {
            return;
        }
        if (nArg3 && pLocal7->a10[2] & 0x2)
        {
            UNITS_SetFlag((UNIT*)hUnit, 8, 1);
            return;
        }
        if (!nArg3 && pLocal7->a10[2] & 0x2 && !sub_00000001409D3170((UNIT*)hUnit, 17))
        {
            UNITS_SetFlag((UNIT*)hUnit, 8, 0);
        }
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409D1BD0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
static __forceinline void sub_0000000140913940(void* a0, int a1, int a2) { dbg_140913940::sub_0000000140913940((void*)a0, a1, a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
struct D2UnitStrc;
static __forceinline void Ask_sub_0000000140262540(D2UnitStrc* a0) { ::Known_140262540::Call(a0); }
static __forceinline void Call_sub_0000000140262540(UNIT* a0) { Ask_sub_0000000140262540((D2UnitStrc*)a0); }

static __forceinline void SKILLS_GetPassiveState(void* pArg1, int nArg2, int nArg3)
{
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < DataTablesGetNumStates(UnitGetGameVersion((UNIT const*)pArg1)), "nShift >= 0 && nShift < DataTablesGetNumStates(UnitGetGameVersion(hUnit))");
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumStates(UnitGetGameVersion((UNIT const*)pArg1)))
    {
        return;
    }
    sub_0000000140913940(pArg1, nArg2, nArg3);
    Call_sub_0000000140262540((UNIT*)pArg1);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
}
struct D2StatListStrc;
struct D2UnitStrc;
struct Object_140914A40;
struct Object_140915990;
struct Object_1409D8F40;
struct UNIT;
struct Object_1409D8F40
{
    void* ap00[1];                          // 0x00
    char _unk0x08[0xFF8];
};

struct D2UnitStrc;
struct D2StatListStrc;
void Merge(D2UnitStrc*, D2StatListStrc*, int);   // 0x000000014020DFF0
static __forceinline void Call_Merge(void* a0, void* a1, int a2) { Merge((D2UnitStrc*)a0, (D2StatListStrc*)a1, a2); }
static __forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* a0, int a1) { return (D2StatListStrc*)dbg_140911C30::STATLIST_GetStatListFromUnitAndState((dbg_140911C30::D2UnitStrc*)a0, a1); }
struct StatListStrc_14020D7D0;
static __forceinline StatListStrc_14020D7D0* Ask_sub_000000014020D7D0(int a0, int a1, int a2, int a3) { return (StatListStrc_14020D7D0*)::Known_14020D7D0::Call(a0, a1, a2, a3); }
static __forceinline void* Call_sub_000000014020D7D0(int a0, int a1, int a2, int a3) { return (void*)Ask_sub_000000014020D7D0(a0, a1, a2, a3); }
static __forceinline void sub_0000000140914A40(Object_140914A40* a0, int a1) { dbg_140914A40::sub_0000000140914A40((dbg_140914A40::Object_140914A40*)a0, a1); }
struct StatList;
static __forceinline int Ask_STATLIST_SetStatValue(unsigned char a0, StatList* a1, int a2, int a3, unsigned short a4) { return (int)::Known_14020E3E0::Call(a0, a1, a2, a3, a4); }
static __forceinline int Call_STATLIST_SetStatValue(unsigned char a0, void* a1, int a2, int a3, unsigned short a4) { return (int)Ask_STATLIST_SetStatValue((unsigned char)a0, (StatList*)a1, a2, a3, (unsigned short)a4); }
static __forceinline int StatsGetStatsInList(void* a0, void* a1, int a2) { return dbg_1409156D0::StatsGetStatsInList((void*)a0, (dbg_1409156D0::Object_1409156D0_2*)a1, a2); }
static __forceinline void sub_0000000140915990(Object_140915990* a0, void* a1) { dbg_140915990::sub_0000000140915990((dbg_140915990::Object_140915990*)a0, (void*)a1); }
static __forceinline int sub_0000000140916320(unsigned char a0, void* a1, void* a2) { return dbg_140916320::sub_0000000140916320((unsigned char)a0, (void*)a1, (dbg_140916320::Object_140916320*)a2); }
static __forceinline void STATES_ToggleState(void* a0, int a1, int a2) { dbg_1409D1BD0::SKILLS_GetPassiveState((void*)a0, a1, a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }

// 0x000000014024A500
int sub_000000014024A500(UNIT* pArg1, int nArg2, int nArg3, void* pArg4)
{
    int nLocal1 = 0;
    if (nArg2 == 0 || UnitGetType(pArg1))
        return nLocal1;
    unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
    D2StatListStrc* pLocal3 = STATLIST_GetStatListFromUnitAndState((D2UnitStrc*)pArg1, 185);
    if (!pLocal3)
    {
        int nLocal4 = UnitGetIdEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Skills\\Skills.cpp", 0x88D);
        int nLocal5 = UnitGetType(pArg1);
        pLocal3 = (D2StatListStrc*)Call_sub_000000014020D7D0(0x8000, nArg2, nLocal5, nLocal4);
        if (!pLocal3)
            return nLocal1;
        sub_0000000140914A40((Object_140914A40*)pLocal3, 185);
        sub_0000000140915990((Object_140915990*)pLocal3, pArg4);
        Call_Merge(pArg1, pLocal3, 1);
        nLocal1 = 2;
    }
    else
    {
        int nLocal6 = 0x7FFFFFFF;
        Object_1409D8F40 tLocal7;
        int nLocal8 = StatsGetStatsInList(pLocal3, &tLocal7, 511);
        for (int nLocal9 = 0; nLocal9 < nLocal8; ++nLocal9)
        {
            int nLocal10 = sub_0000000140916320(nLocal2, pLocal3, &tLocal7.ap00[nLocal9]);
            if (nLocal6 > nLocal10)
                nLocal6 = nLocal10;
        }
        if (nLocal6 > nArg2)
            nLocal1 = 1;
    }
    STATES_ToggleState(pArg1, 185, 1);
    Call_STATLIST_SetStatValue(nLocal2, pLocal3, 359, nArg2, (unsigned short)nArg3);
    return nLocal1;
}

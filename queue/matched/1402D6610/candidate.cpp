#include "D2Assert.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14008A210
{

typedef unsigned char uint8_t;

struct Record_14008A210
{
    char aData[0x15C];
};

struct D2DataTablesStrc
{
    char unk0x00[0x13C8];
    Record_14008A210* pRecords_1368;                    // 0x13C8
    unsigned long long nRecords_1368;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// Returns the record for an id in the version's table, or null when the id is out of range.
// 0x000000014008A210
static __declspec(noinline) Record_14008A210* sub_000000014008A210(uint8_t nVersion, int nId)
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

template<class A0, class A1> __forceinline Record_14008A210* Call(A0&& a0, A1&& a1)
{
    return sub_000000014008A210((uint8_t)a0, (int)a1);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140214DE0
{

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_140214DE0
{
    char data[0x1C0];
};

struct D2DataTablesStrc
{
    char unk0x00[0x15A0];
    Record_140214DE0* pRecords;             // 0x15C0
    uint32_t nRecords;                      // 0x15C8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Returns the record at nIndex in the data version's table at 0x15C0, or null when out of range.
// 0x0000000140214DE0
static __declspec(noinline) Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nIndex >= pTables->nRecords)
        return nullptr;
    return &pTables->pRecords[nIndex];
}

template<class A0, class A1> __forceinline Record_140214DE0* Call(A0&& a0, A1&& a1)
{
    return sub_0000000140214DE0((uint8_t)a0, (uint32_t)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140C6A460) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17

namespace dbg_140381600 {
static __forceinline void* sub_0000000140381600(void* pValue)
{
    return pValue;
}

}
namespace dbg_1406389D0 {
static __forceinline void* sub_00000001406389D0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140C71920 {
struct Object_140C71920;
struct Object_140C71920_1;
struct Object_140C71920_2;
struct Object_140C71920
{
    int n00;                            // 0x00
    unsigned char n04;                  // 0x04
};
struct Object_140C71920_1
{
    int n00;                            // 0x00
};
struct Object_140C71920_2
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_0000000140381600(void* a0) { return (void*)dbg_140381600::sub_0000000140381600((void*)a0); }
static __forceinline void* sub_00000001406389D0(void* a0) { return (void*)dbg_1406389D0::sub_00000001406389D0((void*)a0); }

static __forceinline void* sub_0000000140C71920(Object_140C71920* pArg1, void* pArg2, void* pArg3)
{
    pArg1->n00 = ((Object_140C71920_1*)sub_00000001406389D0(pArg2))->n00;
    pArg1->n04 = ((Object_140C71920_2*)sub_0000000140381600(pArg3))->n00;
    return pArg1;
}

}
namespace dbg_140C72900 {
static __forceinline void* sub_0000000140C72900(void* pValue)
{
    return pValue;
}

}
namespace dbg_140C71A70 {
struct Object_140C71920;
struct Object_140C71920_1;
struct Object_140C71920_2;
struct Object_140C71920
{
    int n00;                            // 0x00
    unsigned char n04;                  // 0x04
};
struct Object_140C71920_1
{
    int n00;                            // 0x00
};
struct Object_140C71920_2
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_0000000140381600(void* a0) { return (void*)dbg_140381600::sub_0000000140381600((void*)a0); }
static __forceinline void* sub_0000000140C72900(void* a0) { return (void*)dbg_140C72900::sub_0000000140C72900((void*)a0); }

static __forceinline void* sub_0000000140C71A70(Object_140C71920* pArg1, void* pArg2, void* pArg3)
{
    pArg1->n00 = ((Object_140C71920_1*)sub_0000000140C72900(pArg2))->n00;
    pArg1->n04 = ((Object_140C71920_2*)sub_0000000140381600(pArg3))->n00;
    return pArg1;
}

}
namespace dbg_140C72C10 {
struct Object_1406AE0B0;
struct Object_1406AE0B0
{
    void* p00;                              // 0x00
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_0000000140C72C10(Object_1406AE0B0* pArg1, void** pArg2, unsigned char* pArg3)
{
    pArg1->p00 = *pArg2;
    pArg1->n08 = *pArg3;
    return pArg1;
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
namespace dbg_1409F4C50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ItemData;
struct UNIT;
struct UNIT
{
    char _unk0x00[0x10];
    int* pMonsterData;                      // 0x10
};

static __forceinline ItemData* UnitGetItemData(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    int* pLocal1 = hUnit->pMonsterData;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A3F7E0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    int n04;                                // 0x04
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int sub_0000000140A3F7E0(UNIT* hItem)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return 2;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return 2;
    return ptItemData->n04;
}
#undef BC_ASSERT
}
namespace dbg_140A40920 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x34];
    int n3C;                                // 0x34
};

static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline int sub_0000000140A40920(UNIT* hItem)
{
    D2_ASSERT(hItem);
    BC_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
    ItemData* ptItemData = UnitGetItemData(hItem);
    D2_ASSERT(ptItemData);
    return ptItemData->n3C;
}
#undef BC_ASSERT
}
namespace dbg_140A48500 {
#define BC_ASSERT(...) ((void)0)
struct Object_140A48500;
struct Object_140A48500_1;
struct Object_140A48500_1
{
    char _unk0x00[0x30];
    int n30;                                // 0x30
};
struct Object_140A48500
{
    char _unk0x00[0x30];
    int n30;                                // 0x30
};

static __forceinline bool sub_0000000140A48500(Object_140A48500* hItem, Object_140A48500_1* hOtherItem)
{
    if (!hItem || !hOtherItem)
    {
        BC_ASSERT(hItem && hOtherItem);
        return false;
    }
    if (hItem->n30 <= 0 || hOtherItem->n30 <= 0)
        return false;
    return hItem->n30 == hOtherItem->n30;
}
#undef BC_ASSERT
}
namespace dbg_140C73370 {
struct Object_140A48500;
struct Object_140A48500_1;
struct Object_140C73370;
struct Object_140C73370
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
};

struct Record_14008A210;
static __forceinline Record_14008A210* Ask_sub_000000014008A210(unsigned char a0, int a1) { return (Record_14008A210*)::Known_14008A210::Call(a0, a1); }
static __forceinline void* Call_sub_000000014008A210(unsigned char a0, int a1) { return (void*)Ask_sub_000000014008A210((unsigned char)a0, a1); }
static __forceinline bool sub_0000000140A48500(Object_140A48500* a0, Object_140A48500_1* a1) { return dbg_140A48500::sub_0000000140A48500((dbg_140A48500::Object_140A48500*)a0, (dbg_140A48500::Object_140A48500_1*)a1); }

static __forceinline bool sub_0000000140C73370(Object_140C73370* pArg1, int nArg2)
{
    void* pLocal1 = Call_sub_000000014008A210(pArg1->n08, nArg2);
    return sub_0000000140A48500((Object_140A48500*)pArg1->p00, (Object_140A48500_1*)pLocal1);
}

}
namespace dbg_140C724D0 {
struct Object_140C724D0;
struct Object_140C724D0
{
    unsigned short n00;                 // 0x00
    unsigned char n02;                  // 0x02
};

static __forceinline bool sub_0000000140C73370(void* a0, int a1) { return dbg_140C73370::sub_0000000140C73370((dbg_140C73370::Object_140C73370*)a0, a1); }

static __forceinline bool sub_0000000140C724D0(Object_140C724D0* pArg1, void* pArg2, void* pArg3)
{
    for (; pArg1 != pArg2; pArg1 = (Object_140C724D0*)(&pArg1->n02))
    {
        if (sub_0000000140C73370(pArg3, pArg1->n00))
        {
            return true;
        }
    }
    return false;
}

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
namespace dbg_140A41D30 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct D2ItemsTxt;
struct UNIT;
struct D2ItemsTxt
{
    char _unk0x00[0x80];
    int n80;                                // 0x80
};

struct Record_140214DE0;
static __forceinline Record_140214DE0* Ask_sub_0000000140214DE0(unsigned char a0, unsigned int a1) { return (Record_140214DE0*)::Known_140214DE0::Call(a0, a1); }
static __forceinline D2ItemsTxt* Call_sub_0000000140214DE0(unsigned char a0, int a1) { return (D2ItemsTxt*)Ask_sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline int sub_0000000140A41D30(UNIT* hItem)
{
    D2_ASSERT(hItem);
    D2_ASSERT(UnitGetType(hItem) == UNIT_ITEM);
    int nLocal1 = UnitGetClassEx(hItem, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp", 0x6F6);
    unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)hItem);
    D2ItemsTxt* ptStats = Call_sub_0000000140214DE0(nLocal2, nLocal1);
    if (!ptStats)
    {
        D2_ASSERT(ptStats);
        return 0;
    }
    return ptStats->n80;
}
#undef BC_ASSERT
}
namespace dbg_140C71BA0 {
struct Object_140C71BA0;
struct Object_140C71BA0_1;
struct Object_140C71BA0
{
    int n00;                            // 0x00
    unsigned char n04;                  // 0x04
};
struct Object_140C71BA0_1
{
    int n00;                            // 0x00
    unsigned char n04;                  // 0x04
};

static __forceinline bool sub_0000000140C71BA0(Object_140C71BA0* pArg1, Object_140C71BA0_1* pArg2)
{
    return pArg1->n00 == pArg2->n00 && pArg1->n04 == pArg2->n04;
}

}
namespace dbg_140C725C0 {
struct Object_140C725C0;
struct Object_140C725C0
{
    char _unk0x00[0x8];
    unsigned char n08;                  // 0x08
};

static __forceinline bool sub_0000000140C71BA0(void* a0, void* a1) { return dbg_140C71BA0::sub_0000000140C71BA0((dbg_140C71BA0::Object_140C71BA0*)a0, (dbg_140C71BA0::Object_140C71BA0_1*)a1); }

static __forceinline unsigned long long sub_0000000140C725C0(Object_140C725C0* pArg1, void* pArg2, void* pArg3)
{
    unsigned long long nLocal1 = 0;
    for (; pArg1 != pArg2; pArg1 = (Object_140C725C0*)(&pArg1->n08))
    {
        if (sub_0000000140C71BA0(pArg1, pArg3))
        {
            ++nLocal1;
        }
    }
    return nLocal1;
}

}
struct UNIT;
struct D2QuestItemStrc
{
    int nCode;                              // 0x00
    unsigned char n13A;                   // 0x04

    __forceinline D2QuestItemStrc(int& a0, unsigned char& a1) { dbg_140C71920::sub_0000000140C71920((dbg_140C71920::Object_140C71920*)this, (void*)&a0, (void*)&a1); }
};
static __forceinline D2QuestItemStrc sub_0000000140C71A70(int&& a0, unsigned char& a1) { alignas(D2QuestItemStrc) char b_[sizeof(D2QuestItemStrc)]; dbg_140C71A70::sub_0000000140C71A70((dbg_140C71A70::Object_140C71920*)b_, (void*)&a0, (void*)&a1); return (D2QuestItemStrc&&)b_; }
struct D2UniqueItemsTxt
{
    char _unk0x000[0x30];
    int nCarryOne;                          // 0x030
};
struct D2ItemsTxt
{
    char _unk0x000[0x13A];
    unsigned char n13A;                   // 0x13A
};
struct D2SameUniqueStrc
{
    D2UniqueItemsTxt** pptUnique;           // 0x00
    unsigned char* pnVersion;               // 0x08

    __forceinline D2SameUniqueStrc(D2UniqueItemsTxt*& a0, unsigned char& a1) { dbg_140C72C10::sub_0000000140C72C10((dbg_140C72C10::Object_1406AE0B0*)this, (void**)&a0, (unsigned char*)&a1); }
};

static __forceinline unsigned char UnitGetGameVersion(UNIT* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int sub_0000000140A3F7E0(UNIT* a0) { return dbg_140A3F7E0::sub_0000000140A3F7E0((dbg_140A3F7E0::UNIT*)a0); }
static __forceinline int sub_0000000140A40920(UNIT* a0) { return dbg_140A40920::sub_0000000140A40920((dbg_140A40920::UNIT*)a0); }
struct Record_14008A210;
static __forceinline Record_14008A210* Ask_sub_000000014008A210(unsigned char a0, int a1) { return (Record_14008A210*)::Known_14008A210::Call(a0, a1); }
static __forceinline D2UniqueItemsTxt* Call_sub_000000014008A210(unsigned char a0, int a1) { return (D2UniqueItemsTxt*)Ask_sub_000000014008A210((unsigned char)a0, a1); }
static __forceinline bool sub_0000000140C724D0(short* a0, short* a1, D2SameUniqueStrc a2) { return dbg_140C724D0::sub_0000000140C724D0((dbg_140C724D0::Object_140C724D0*)a0, (void*)a1, (void*)&a2); }
struct Record_140214DE0;
static __forceinline Record_140214DE0* Ask_sub_0000000140214DE0(unsigned char a0, unsigned int a1) { return (Record_140214DE0*)::Known_140214DE0::Call(a0, a1); }
static __forceinline D2ItemsTxt* Call_sub_0000000140214DE0(unsigned char a0, int a1) { return (D2ItemsTxt*)Ask_sub_0000000140214DE0((unsigned char)a0, (unsigned int)a1); }
static __forceinline int UnitGetClassEx(UNIT* a0, const char* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int UnitGetItemCode(UNIT* a0) { return dbg_140A41D30::sub_0000000140A41D30((dbg_140A41D30::UNIT*)a0); }
static __forceinline unsigned long long sub_0000000140C725C0(D2QuestItemStrc* a0, D2QuestItemStrc* a1, const D2QuestItemStrc& a2) { return (unsigned long long)dbg_140C725C0::sub_0000000140C725C0((dbg_140C725C0::Object_140C725C0*)a0, (void*)a1, (void*)&a2); }

// 0x00000001402D6610
bool sub_00000001402D6610(UNIT* hItem, short* pFirst, short* pLast, D2QuestItemStrc* ptFirst, D2QuestItemStrc* ptLast)
{
    unsigned char nVersion = UnitGetGameVersion(hItem);
    if (sub_0000000140A3F7E0(hItem) == 7 && sub_0000000140A40920(hItem) >= 0)
    {
        int nUnique = sub_0000000140A40920(hItem);
        D2UniqueItemsTxt* ptUnique = Call_sub_000000014008A210(nVersion, nUnique);
        if (ptUnique && ptUnique->nCarryOne > 0 && sub_0000000140C724D0(pFirst, pLast, D2SameUniqueStrc(ptUnique, nVersion)))
            return true;
    }
    D2ItemsTxt* ptItemsTxt = Call_sub_0000000140214DE0(nVersion, UnitGetClassEx(hItem, __FILE__, __LINE__));
    if (ptItemsTxt && ptItemsTxt->n13A)
    {
    int dwCode = UnitGetItemCode(hItem);
    if (sub_0000000140C725C0(ptFirst, ptLast, D2QuestItemStrc(dwCode, ptItemsTxt->n13A)))
        return true;
    switch ((unsigned int)dwCode)
    {
    case ' 43j':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' 43g', ptItemsTxt->n13A)))
            return true;
        break;
    case ' 43g':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' 43j', ptItemsTxt->n13A)))
            return true;
        break;
    case ' skb':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' dkb', ptItemsTxt->n13A)))
            return true;
        break;
    case ' dkb':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' skb', ptItemsTxt->n13A)))
            return true;
        break;
    case ' 33d':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' 33g', ptItemsTxt->n13A)))
            return true;
        break;
    case ' 33g':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' 33d', ptItemsTxt->n13A)))
            return true;
        break;
    case ' tsh':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' fsm', ptItemsTxt->n13A)))
            return true;
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' piv', ptItemsTxt->n13A)))
            return true;
        break;
    case ' fsm':
    case ' piv':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' tsh', ptItemsTxt->n13A)))
            return true;
        break;
    case ' 2fq':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' 1fq', ptItemsTxt->n13A)))
            return true;
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' rhq', ptItemsTxt->n13A)))
            return true;
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' yeq', ptItemsTxt->n13A)))
            return true;
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' rbq', ptItemsTxt->n13A)))
            return true;
        break;
    case ' 1fq':
    case ' rbq':
    case ' rhq':
    case ' yeq':
        if (sub_0000000140C725C0(ptFirst, ptLast, sub_0000000140C71A70((int)' 2fq', ptItemsTxt->n13A)))
            return true;
        break;
    }
    }
    return false;
}

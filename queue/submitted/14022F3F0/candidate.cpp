// The Debug build's source for this function (Iblis-2R-Debug 0x140A507C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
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
    BC_ASSERT(hUnit);
    int* pLocal1 = hUnit->pMonsterData;
    BC_ASSERT_TEXT(*pLocal1 == 0xD2D2D2D2, "ptItemData->dwDebugTag == (DWORD)ITEMDATA_DEBUGTAG");
    return (ItemData*)pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140A40BB0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct Object_140A40BB0;
struct UNIT;
struct Object_140A40BB0
{
    char _unk0x00[0x10];
};
#pragma pack(push, 1)
struct ItemData
{
    char _unk0x00[0x1C];
    Object_140A40BB0 t24;                   // 0x1C
    unsigned char n34;                      // 0x2C
};
#pragma pack(pop)

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline void sub_0000000140A40BB0(UNIT* hItem, Object_140A40BB0* pArg2)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return;
    ptItemData->t24 = *pArg2;
    ptItemData->n34 = 1;
}
#undef BC_ASSERT
}
struct Object_140A40BB0;
struct UNIT;
struct Object_140A40BB0
{
    unsigned char an00[1];                  // 0x00
    char _unk0x01[0xF];
};

static __forceinline void sub_0000000140A40BB0(UNIT* a0, Object_140A40BB0* a1) { dbg_140A40BB0::sub_0000000140A40BB0((dbg_140A40BB0::UNIT*)a0, (dbg_140A40BB0::Object_140A40BB0*)a1); }
int sub_0000000140A50780(void*, void*);   // 0x000000014075C540
// iblis: differs the debug build's source gives it this prototype

// 0x000000014022F3F0
void sub_000000014022F3F0(UNIT* pArg1, void* pArg2, int nArg3, unsigned int nArg4)
{
    if (nArg3 != 0 && nArg4 > 86 && sub_0000000140A50780(pArg2, (void*)1))
    {
        Object_140A40BB0 tLocal1;
        if (nArg4 <= 96)
        {
            unsigned int nLocal2 = sub_0000000140A50780(pArg2, (void*)32);
            unsigned int nLocal3 = sub_0000000140A50780(pArg2, (void*)32);
            nArg4 <= 93 ? 0 : sub_0000000140A50780(pArg2, (void*)32);
            memset(&tLocal1.an00[0], 0, 8);
            for (int nLocal5 = 0; nLocal5 < 4; ++nLocal5)
            {
                tLocal1.an00[nLocal5 + 8] = (unsigned char)(nLocal2 >> (nLocal5 << 3) & 0xFF);
            }
            for (int nLocal6 = 0; nLocal6 < 4; ++nLocal6)
            {
                tLocal1.an00[nLocal6 + 12] = (unsigned char)(nLocal3 >> (nLocal6 << 3) & 0xFF);
            }
        }
        else
        {
            for (int nLocal7 = 0; nLocal7 < 16; ++nLocal7)
            {
                tLocal1.an00[nLocal7] = sub_0000000140A50780(pArg2, (void*)8);
            }
        }
        sub_0000000140A40BB0(pArg1, &tLocal1);
    }
}

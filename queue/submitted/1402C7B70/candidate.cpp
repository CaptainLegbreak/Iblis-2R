// The Debug build's source for this function (Iblis-2R-Debug 0x140BCFD40) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143776A30 {
struct Object_143776A30;
struct Object_143776A30
{
    unsigned char n00;                  // 0x00
};

extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long strlen(const char*);

static __forceinline void* bcStrCopy(void* pArg1, unsigned long long nArg2, void* pArg3)
{
    void* pLocal1 = (void*)strlen((const char*)pArg3);
    if (nArg2 > 0)
    {
        --nArg2;
        unsigned long long nLocal2 = pLocal1 < (void*)nArg2 ? (unsigned long long)pLocal1 : nArg2;
        memcpy(pArg1, pArg3, nLocal2);
        ((Object_143776A30*)((char*)pArg1 + nLocal2))->n00 = 0;
    }
    return pLocal1;
}

}
namespace dbg_1404853B0 {
struct Registry_1409A3300;

static __forceinline void bcStrCopy(Registry_1409A3300* a0, int a1, void* a2) { dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)a1, (void*)a2); }

static __forceinline void sub_00000001404853B0(Registry_1409A3300* pArg1, void* pArg2)
{
    bcStrCopy(pArg1, 61, pArg2);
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
namespace dbg_140A43DE0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_ITEM = 4,
};
struct ItemData;
struct UNIT;
struct ItemData
{
    char _unk0x00[0x55];
    unsigned char n5D;                      // 0x5D
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline ItemData* UnitGetItemData(UNIT* a0) { return (ItemData*)dbg_1409F4C50::UnitGetItemData((dbg_1409F4C50::UNIT*)a0); }

static __forceinline void sub_0000000140A43DE0(UNIT* hItem, unsigned char nArg2)
{
    BC_ASSERT(hItem && UnitGetType(hItem) == UNIT_ITEM);
    if (!hItem || UnitGetType(hItem) != 4)
        return;
    ItemData* ptItemData = UnitGetItemData(hItem);
    BC_ASSERT(ptItemData);
    if (!ptItemData)
        return;
    ptItemData->n5D = nArg2;
}
#undef BC_ASSERT
}
struct Registry_1409A3300;
struct UNIT;
struct Object_140BCFD40;
struct Object_140BCFD40_1;
struct Object_140BCFD40
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
    int n18;                            // 0x18
    char _unk0x1C[0x4];
    int n20;                            // 0x20
    int n24;                            // 0x24
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    void* p30;                          // 0x30
    unsigned short n38;                 // 0x38
    unsigned short n3A;                 // 0x3A
    int n3C;                            // 0x3C
    int n40;                            // 0x40
    int n44;                            // 0x44
    int n48;                            // 0x48
    int n4C;                            // 0x4C
    int n50;                            // 0x50
    int n54;                            // 0x54
    int n58;                            // 0x58
    int n5C;                            // 0x5C
    unsigned char n60;                  // 0x60
    char _unk0x61[0x7];
    unsigned char n68;                  // 0x68
    char _unk0x69[0x67];
};
#pragma pack(push, 1)
struct Object_140BCFD40_1
{
    char _unk0x00[0x2];
    int n02;                            // 0x02
    int n06;                            // 0x06
    unsigned char n0A;                  // 0x0A
    unsigned char n0B;                  // 0x0B
    int n0C;                            // 0x0C
    int n10;                            // 0x10
    int n14;                            // 0x14
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
    int n24;                            // 0x24
    int n28;                            // 0x28
    int n2C;                            // 0x2C
    unsigned char n30;                  // 0x30
    unsigned char n31;                  // 0x31
    unsigned char n32;                  // 0x32
    char _unk0x33[0x3C];
    unsigned short n6F;                 // 0x6F
};
#pragma pack(pop)

static __forceinline void sub_00000001404853B0(Registry_1409A3300* a0, void* a1) { dbg_1404853B0::sub_00000001404853B0((dbg_1404853B0::Registry_1409A3300*)a0, (void*)a1); }
struct Unit;
void sub_000000014022CF60(Unit*, int);   // 0x000000014022CF60
static __forceinline void Call_sub_000000014022CF60(UNIT* a0, int a1) { sub_000000014022CF60((Unit*)a0, a1); }
static __forceinline void sub_0000000140A43DE0(UNIT* a0, unsigned char a1) { dbg_140A43DE0::sub_0000000140A43DE0((dbg_140A43DE0::UNIT*)a0, (unsigned char)a1); }
struct D2UnitStrc;
struct D2GameStrc;
struct D2ItemDropStrc;
D2UnitStrc* D2GAME_CreateItemEx(D2GameStrc*, D2ItemDropStrc*, int);   // 0x00000001402E2660
static __forceinline void* Call_D2GAME_CreateItemEx(void* a0, void* a1, int a2) { return (void*)D2GAME_CreateItemEx((D2GameStrc*)a0, (D2ItemDropStrc*)a1, a2); }
extern "C" void* memset(void*, int, unsigned long long);

// 0x00000001402C7B70
void* PLRSAVE_CreateItemFromSavedData(void* pArg1, Object_140BCFD40_1* pArg2)
{
    Object_140BCFD40 tLocal1;
    memset(&tLocal1, 0, 200);
    tLocal1.p10 = pArg1;
    tLocal1.n3A = pArg2->n6F;
    tLocal1.n18 = pArg2->n02;
    tLocal1.n20 = pArg2->n06;
    tLocal1.n24 = pArg2->n0A;
    tLocal1.n28 = pArg2->n18;
    tLocal1.n2C = pArg2->n1C;
    tLocal1.p30 = 0;
    tLocal1.n38 = 1;
    tLocal1.n40 = pArg2->n0B;
    tLocal1.n44 = pArg2->n0C;
    tLocal1.n48 = pArg2->n10;
    tLocal1.n4C = pArg2->n14;
    tLocal1.n58 = pArg2->n28;
    tLocal1.n5C = pArg2->n2C;
    tLocal1.n54 = pArg2->n24;
    tLocal1.n50 = pArg2->n20;
    tLocal1.n3C = 1;
    sub_00000001404853B0((Registry_1409A3300*)(&tLocal1.n68), &pArg2->n32);
    tLocal1.n60 = pArg2->n31;
    void* pLocal2 = Call_D2GAME_CreateItemEx(pArg1, &tLocal1, 0);
    if (!pLocal2)
    {
        return 0;
    }
    Call_sub_000000014022CF60((UNIT*)pLocal2, pArg2->n20);
    sub_0000000140A43DE0((UNIT*)pLocal2, pArg2->n30);
    return pLocal2;
}

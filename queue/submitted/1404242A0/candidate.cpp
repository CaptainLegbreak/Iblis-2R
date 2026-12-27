// The Debug build's source for this function (Iblis-2R-Debug 0x140E42E50) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_1409F3900 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_1409F67C0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int sub_00000001409F3900(void* a0, int a1) { return dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)a1); }
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned int UNITS_GetUnitMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }

static __forceinline int UnitIsDead(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 1;
    if (sub_00000001409F3900(hUnit, 0x10000))
        return 1;
    switch (UnitGetType(hUnit))
    {
    case 1:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (sub_00000001409F3980(hUnit, 0x4000000))
        return 1;
    return 0;
}
#undef BC_ASSERT
}
namespace dbg_140B95BA0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2AiControlStrc;
struct Object_140B95BA0;
struct UNIT;
struct Object_140B95BA0
{
    char _unk0x00[0x30];
    void* p30;                              // 0x30
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140B95BA0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return nullptr;
    UNIT* pLocal1 = hUnit;
    BC_ASSERT_TEXT(pLocal1->pMonsterData, "ptUnit->uTypeData.ptMonsterInfo");
    if (!pLocal1->pMonsterData)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->pMonsterData->p30, "ptUnit->uTypeData.ptMonsterInfo->tUser.tServer.hAi");
    return (D2AiControlStrc*)pLocal1->pMonsterData->p30;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140CC4520 {
struct D2AiControlStrc;
struct UNIT;
struct D2AiControlStrc
{
    char _unk0x00[0x60];
    void* p60;                              // 0x60
    int n68;                                // 0x68
    int n6C;                                // 0x6C
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* a0) { return (D2AiControlStrc*)dbg_140B95BA0::CMNACCESS_GetMonsterUnk30((dbg_140B95BA0::UNIT*)a0); }

static __forceinline void sub_0000000140CC4520(UNIT* pArg1, int* pArg2, int* pArg3)
{
    if (UnitGetType(pArg1) != 1)
    {
        *pArg2 = -1;
        return;
    }
    D2AiControlStrc* pLocal1 = CMNACCESS_GetMonsterUnk30(pArg1);
    if (!pLocal1->p60)
    {
        *pArg2 = -1;
        return;
    }
    *pArg2 = pLocal1->n68;
    *pArg3 = pLocal1->n6C;
}

}
struct D2GameStrc;
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct D2UnitStrc;
bool sub_000000014023D130(D2UnitStrc*, bool, bool, bool, bool);   // 0x000000014023D130
static __forceinline bool Call_sub_000000014023D130(UNIT* a0, unsigned char a1, unsigned char a2, unsigned char a3, unsigned char a4) { return (bool)sub_000000014023D130((D2UnitStrc*)a0, (bool)a1, (bool)a2, (bool)a3, (bool)a4); }
static __forceinline int UnitIsDead(UNIT* a0) { return dbg_1409F67C0::UnitIsDead((dbg_1409F67C0::UNIT*)a0); }
static __forceinline void sub_0000000140CC4520(void* a0, void* a1, void* a2) { dbg_140CC4520::sub_0000000140CC4520((dbg_140CC4520::UNIT*)a0, (int*)a1, (int*)a2); }

// 0x00000001404242A0
int sub_00000001404242A0(D2GameStrc* ptGame, UNIT* hUnit)
{
    if (UnitGetType(hUnit) != 1)
        return 0;
    if (!Call_sub_000000014023D130(hUnit, true, true, true, true))
        return 0;
    if (UnitIsDead(hUnit))
        return 0;
    int nOwnerId;
    int nOwnerType;
    sub_0000000140CC4520(hUnit, &nOwnerId, &nOwnerType);
    if (nOwnerId != -1 && nOwnerType == 0)
        return 0;
    return 1;
}

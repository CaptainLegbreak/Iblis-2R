// The Debug build's source for this function (Iblis-2R-Debug 0x140CCE8A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3900 {
#define D2_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef D2_ASSERT
}
namespace dbg_1409F3980 {
#define D2_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
}
#undef D2_ASSERT
}
namespace dbg_1409F3CD0 {
#define D2_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef D2_ASSERT
}
namespace dbg_1409F3EF0 {
#define D2_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef D2_ASSERT
}
namespace dbg_1409F67C0 {
#define D2_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int sub_00000001409F3900(void* a0, int a1) { return dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)a1); }
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned int UNITS_GetUnitMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }

static __forceinline int UnitIsDead(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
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
#undef D2_ASSERT
}
namespace dbg_1409F37A0 {
#define D2_ASSERT_TEXT(expr, text) ((void)0)
#define D2_ASSERT(...) ((void)0)
struct D2PlayerDataStrc;
enum D2UnitType { UNIT_PLAYER = 0 };
struct UNIT
{
    D2UnitType dwUnitType;
    unsigned char padding[0x10 - sizeof(int)];
    D2PlayerDataStrc* pMonsterData;
};
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* ptUnit)
{
    UNIT* pUnit = ptUnit;
    D2_ASSERT_TEXT(pUnit, "ptUnit");
    D2_ASSERT_TEXT(pUnit->dwUnitType == UNIT_PLAYER, "ptUnit->eType == UNIT_PLAYER");
    return pUnit->pMonsterData;
}
#undef D2_ASSERT_TEXT
#undef D2_ASSERT
}
namespace dbg_140C99910 {
struct UNIT;
struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                           // +0xF0
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* a0) { return (D2PlayerDataStrc*)dbg_1409F37A0::UnitGetPlayerInfo((dbg_1409F37A0::UNIT*)a0); }

static __forceinline D2ClientStrc* UnitGetClient(UNIT* pPlayer)
{
    if (!pPlayer || UnitGetType(pPlayer) != 0)
        return nullptr;
    D2PlayerDataStrc* pData = UnitGetPlayerInfo(pPlayer);
    return pData->pClient;
}

}
struct D2ClientStrc;
struct Object_140CCE8A0;
struct UNIT;
struct Object_140CCE8A0
{
    char _unk0x00[0x170];
    int n170;                               // 0x170
};
struct D2ClientStrc
{
    char _unk0x00[0x4DC];
    int n4DC;                               // 0x4DC
};

struct Unit_140281A90;
int sub_0000000140281A90(Unit_140281A90*, int, int);   // 0x0000000140281A90
static __forceinline int Call_sub_0000000140281A90(void* a0, int a1, int a2) { return (int)sub_0000000140281A90((Unit_140281A90*)a0, a1, a2); }
static __forceinline int UnitIsDead(UNIT* a0) { return dbg_1409F67C0::UnitIsDead((dbg_1409F67C0::UNIT*)a0); }
static __forceinline D2ClientStrc* UnitGetClient(UNIT* a0) { return (D2ClientStrc*)dbg_140C99910::UnitGetClient((dbg_140C99910::UNIT*)a0); }

// 0x00000001402F2500
int sub_00000001402F2500(Object_140CCE8A0* pArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    if (UnitIsDead(pArg2))
        return 2;
    D2ClientStrc* pLocal1 = UnitGetClient(pArg2);
    if (!pLocal1)
        return 2;
    int nLocal2 = 45;
    int nLocal3 = 15;
    int nLocal4 = 4;
    int nLocal5 = Call_sub_0000000140281A90(pArg2, nArg3, nArg4);
    bool bLocal6 = pArg1->n170 < pLocal1->n4DC;
    int nLocal7 = 0;
    if (nLocal5 > 45)
        nLocal7 = 2;
    else if (bLocal6)
    {
        if (nLocal5 > 4)
            nLocal7 = 2;
        else
        {
            pLocal1->n4DC = pArg1->n170;
            nLocal7 = 0;
        }
    }
    else if (nLocal5 > 15)
        nLocal7 = 1;
    return nLocal7;
}

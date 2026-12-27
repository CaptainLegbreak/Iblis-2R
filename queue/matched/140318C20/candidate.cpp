// The Debug build's source for this function (Iblis-2R-Debug 0x140D772D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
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
namespace dbg_140512830 {
static __forceinline long long sub_0000000140512830(char* pThis)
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
namespace dbg_14069E2F0 {
struct D2DataTablesStrc;
struct Object_14069E2F0;
struct Object_14069E2F0
{
    char _unk0x00[0x12D8];
    unsigned char n12D8;                    // 0x12D8
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_0000000140512830(void* a0) { return (void*)(unsigned long long)dbg_140512830::sub_0000000140512830((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumPetTypes(unsigned char nArg1)
{
    return sub_0000000140382210(sub_0000000140512830(&((Object_14069E2F0*)DATATBLS_GetDataTables(nArg1))->n12D8));
}

}
namespace dbg_1409F37A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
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
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == UNIT_PLAYER);
    return pUnit->pMonsterData;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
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
namespace dbg_140D78CD0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140D78CD0;
struct Object_140D78CD0_1;
struct Object_140D78CD0
{
    void* p00;                          // 0x00
};
struct Object_140D78CD0_1
{
    void* _unk0x00[4];
};

static __forceinline int DataTablesGetNumPetTypes(unsigned char a0) { return dbg_14069E2F0::DataTablesGetNumPetTypes((unsigned char)a0); }

static __forceinline void* sub_0000000140D78CD0(unsigned char nArg1, Object_140D78CD0* pArg2, int nArg3)
{
    if (nArg3 < 0 || nArg3 >= DataTablesGetNumPetTypes(nArg1))
    {
        return 0;
    }
    return (Object_140D78CD0_1*)pArg2->p00 + nArg3;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
struct D2PlayerDataStrc;
struct Object_140D772D0;
struct UNIT;
struct Object_140D772D0
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
    char _unk0x09[0xF];
    Object_140D772D0* p18;                  // 0x18
};
struct D2PlayerDataStrc
{
    char _unk0x00[0x98];
    void* pPetList;                         // 0x98
};

static __forceinline int DataTablesGetNumPetTypes(unsigned char a0) { return dbg_14069E2F0::DataTablesGetNumPetTypes((unsigned char)a0); }
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* a0) { return (D2PlayerDataStrc*)dbg_1409F37A0::UnitGetPlayerInfo((dbg_1409F37A0::UNIT*)a0); }
static __forceinline void* sub_0000000140D78CD0(unsigned char a0, void* a1, int a2) { return (void*)dbg_140D78CD0::sub_0000000140D78CD0((unsigned char)a0, (dbg_140D78CD0::Object_140D78CD0*)a1, a2); }

// 0x0000000140318C20
void* sub_0000000140318C20(UNIT* pArg1, int nArg2)
{
    D2PlayerDataStrc* ptInfo = UnitGetPlayerInfo(pArg1);
    void* pLocal1 = nullptr;
    D2_ASSERT(ptInfo);
    pLocal1 = ptInfo->pPetList;
    if (!pLocal1)
        return nullptr;
    for (int nLocal2 = 1; nLocal2 < DataTablesGetNumPetTypes((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet)); ++nLocal2)
    {
        Object_140D772D0** pLocal3 = (Object_140D772D0**)sub_0000000140D78CD0((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet), pLocal1, nLocal2);
        if (pLocal3)
        {
            Object_140D772D0* pLocal4 = *pLocal3;
            while (pLocal4)
            {
                if (pLocal4->n04 == nArg2)
                    return &pLocal4->n08;
                pLocal4 = pLocal4->p18;
            }
        }
    }
    return nullptr;
}

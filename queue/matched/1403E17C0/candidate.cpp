// The Debug build's source for this function (Iblis-2R-Debug 0x140CB4B80) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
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
namespace dbg_1403A9670 {
static __forceinline long long sub_00000001403A9670(char* pThis)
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
namespace dbg_1403A8560 {
struct D2DataTablesStrc;
struct Object_1403A8560;
struct Object_1403A8560
{
    char _unk0x00[0xF58];
    unsigned char nF58;                     // 0xF58
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001403A9670(void* a0) { return (void*)(unsigned long long)dbg_1403A9670::sub_00000001403A9670((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetMonsterCount(unsigned char nArg1)
{
    return sub_0000000140382210(sub_00000001403A9670(&((Object_1403A8560*)DATATBLS_GetDataTables(nArg1))->nF58));
}

}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
struct UNIT;
struct D2SpawnClassStrc
{
    int nKind;                              // 0x00
    char _unk0x04[0x4];
    int nClassId;                           // 0x08
};
struct D2MonStatsTxt
{
    char _unk0x00[0x5A];
    short awSpawn[2];                       // 0x5A
};

static __forceinline int DataTablesGetMonsterCount(unsigned char a0) { return dbg_1403A8560::DataTablesGetMonsterCount((unsigned char)a0); }
struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline int UnitGetClassEx(UNIT* a0, const char* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

// 0x00000001403E17C0
unsigned short sub_00000001403E17C0(UNIT* hUnit, D2SpawnClassStrc* ptSpawn, int* pnNext)
{
    short nClassId = -1;
    unsigned char nVersion = (!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet);
    if (ptSpawn->nKind == 0)
    {
        if (ptSpawn->nClassId > -1 && ptSpawn->nClassId < DataTablesGetMonsterCount(nVersion))
            nClassId = ptSpawn->nClassId;
    }
    else
    {
        if (ptSpawn->nKind == 1)
        {
            D2MonStatsTxt* ptMonsterStats = (D2MonStatsTxt*)Call_sub_00000001400670E0(nVersion, UnitGetClassEx(hUnit, __FILE__, __LINE__));
            if (ptMonsterStats && ptMonsterStats->awSpawn[0] > -1 && ptMonsterStats->awSpawn[0] < DataTablesGetMonsterCount(nVersion))
            {
                int nClasses = 1;
                if (ptMonsterStats->awSpawn[1] > -1 && ptMonsterStats->awSpawn[1] < DataTablesGetMonsterCount(nVersion))
                    ++nClasses;
                nClassId = ptMonsterStats->awSpawn[*pnNext];
                ++*pnNext;
                if (*pnNext >= nClasses)
                    *pnNext = 0;
            }
        }
        if (nClassId == -1)
            nClassId = UnitGetClassEx(hUnit, __FILE__, __LINE__);
    }
    return nClassId;
}

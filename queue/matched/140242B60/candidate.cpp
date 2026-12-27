// The Debug build's source for this function (Iblis-2R-Debug 0x140A716B0) with the calls the Release build inlines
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
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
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
namespace dbg_140ADD070 {
struct Object_140ADD070;
struct UNIT;
struct Object_140ADD070
{
    char _unk0x00[0x80];
    short n80;                              // 0x80
    short n82;                              // 0x82
};

struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline void sub_0000000140ADD070(UNIT* pArg1, int* pArg2, int* pArg3)
{
    if (pArg1 && UnitGetType(pArg1) == 1)
    {
        int nLocal1 = UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Monsters\\Monsters.cpp", 792);
        unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
        Object_140ADD070* pLocal3 = (Object_140ADD070*)Call_sub_00000001400670E0(nLocal2, nLocal1);
        if (pLocal3)
        {
            *pArg2 = pLocal3->n80;
            *pArg3 = pLocal3->n82;
            return;
        }
    }
    *pArg2 = -1;
    *pArg3 = -1;
}

}
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
int ITEMSIsA(void*, int);   // 0x000000014022CD00
static __forceinline int Call_ITEMSIsA(UNIT* a0, int a1) { return (int)ITEMSIsA((void*)a0, a1); }
struct Unit;
int sub_00000001402273E0(Unit*);   // 0x00000001402273E0
static __forceinline int Call_sub_00000001402273E0(void* a0) { return (int)sub_00000001402273E0((Unit*)a0); }
struct Unit;
int sub_0000000140227450(Unit*);   // 0x0000000140227450
static __forceinline int Call_sub_0000000140227450(void* a0) { return (int)sub_0000000140227450((Unit*)a0); }
struct Unit;
int sub_000000014022D3B0(Unit*, Unit*, unsigned char);   // 0x000000014022D3B0
// iblis: differs the debug build's source gives it this prototype
static __forceinline int Call_sub_000000014022D3B0(UNIT* a0, UNIT* a1, unsigned char a2) { return (int)sub_000000014022D3B0((Unit*)a0, (Unit*)a1, (unsigned char)a2); }
static __forceinline void sub_0000000140ADD070(UNIT* a0, int* a1, int* a2) { dbg_140ADD070::sub_0000000140ADD070((dbg_140ADD070::UNIT*)a0, (int*)a1, (int*)a2); }

// 0x0000000140242B60
int sub_0000000140242B60(UNIT* pArg1, UNIT* pArg2, UNIT* pArg3, int nArg4)
{
    if (!pArg2 || !pArg3)
        return 1;
    if (Call_sub_00000001402273E0(pArg2) && Call_ITEMSIsA(pArg3, Call_sub_00000001402273E0(pArg2)))
        return 1;
    if (Call_sub_00000001402273E0(pArg3) && Call_ITEMSIsA(pArg2, Call_sub_00000001402273E0(pArg3)))
        return 1;
    if (Call_sub_0000000140227450(pArg2) || Call_sub_0000000140227450(pArg3))
        return 0;
    unsigned char nLocal1 = 1;
    if (Call_sub_000000014022D3B0(pArg1, pArg2, nLocal1) == 2)
        return 0;
    if (Call_sub_000000014022D3B0(pArg1, pArg3, nLocal1) == 2)
        return 0;
    bool bLocal2 = nArg4 == 4 || nArg4 == 11;
    bool bLocal3 = nArg4 == 5 || nArg4 == 12;
    if (Call_ITEMSIsA(pArg2, 45) && Call_ITEMSIsA(pArg3, 45) && (bLocal2 || bLocal3))
    {
        if (UnitGetType(pArg1) == 1)
        {
            int nLocal4;
            int nLocal5;
            sub_0000000140ADD070(pArg1, &nLocal4, &nLocal5);
            int nLocal6 = bLocal2 ? nLocal4 : nLocal5;
            int nLocal7 = bLocal2 ? nLocal5 : nLocal5;
            return nLocal6 != -1 && Call_ITEMSIsA(pArg2, nLocal6) && nLocal7 != -1 && Call_ITEMSIsA(pArg3, nLocal7) ? 1 : 0;
        }
        if (UnitGetType(pArg1))
            return 0;
        if (UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0x13E4) == 4)
            return 1;
        if (UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Inventory\\Inventory.cpp", 0x13E9) == 6 && Call_ITEMSIsA(pArg2, 68) && Call_ITEMSIsA(pArg3, 68))
            return 1;
        return 0;
    }
    if (!Call_ITEMSIsA(pArg2, 45) && !Call_ITEMSIsA(pArg3, 45))
        return 0;
    return 1;
}

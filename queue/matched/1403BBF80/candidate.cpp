// The Debug build's source for this function (Iblis-2R-Debug 0x140E91560) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_140E8F300 {
struct UNIT;
struct Object_140E8F300;
struct Object_140E8F300
{
    char _unk0x00[0x89];
    unsigned char n89;                  // 0x89
};

struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline int sub_0000000140E8F300(void* pArg1)
{
    if (!pArg1)
    {
        return 0;
    }
    switch (UnitGetType((UNIT*)pArg1))
    {
    case 0:
        return 14;
    case 1:
    {
        int nLocal1 = UnitGetClassEx((UNIT*)pArg1, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Ai\\AiUtil.cpp", 545);
        unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
        Object_140E8F300* pLocal3 = (Object_140E8F300*)Call_sub_00000001400670E0(nLocal2, nLocal1);
        if (!pLocal3)
        {
            return 0;
        }
        return pLocal3->n89;
    }
    }
    return 0;
}

}
struct Object_140E91560;
struct Object_140E91560
{
    void* p00;                              // 0x00
    char _unk0x08[0x10];
    int n18;                                // 0x18
    char _unk0x1C[0xC];
    void* p28;                              // 0x28
};

static __forceinline int sub_0000000140E8F300(void* a0) { return dbg_140E8F300::sub_0000000140E8F300((void*)a0); }
struct Unit;
int sub_00000001403BACE0(Unit*, Unit*);   // 0x00000001403BACE0
static __forceinline int Call_sub_00000001403BACE0(void* a0, void* a1) { return (int)sub_00000001403BACE0((Unit*)a0, (Unit*)a1); }
struct D2UnitStrc;
int AIUTIL_HasClearApproachToTarget(D2UnitStrc*, D2UnitStrc*);   // 0x00000001403BB0D0
static __forceinline int Call_AIUTIL_HasClearApproachToTarget(void* a0, void* a1) { return (int)AIUTIL_HasClearApproachToTarget((D2UnitStrc*)a0, (D2UnitStrc*)a1); }
int sub_00000001403BBB80(void*, void*, void*);   // 0x00000001403BBB80
// iblis: differs the debug build's source gives it this prototype

// 0x00000001403BBF80
int AIUTIL_TargetCallback_SelectHighThreatTargetWithClearApproach(void* pArg1, void* pArg2, void* pArg3, Object_140E91560* pArg4)
{
    if (pArg3 == pArg4->p28)
        return 0;
    if (!sub_00000001403BBB80(pArg1, pArg2, pArg3))
        return 0;
    int nLocal1 = Call_sub_00000001403BACE0(pArg3, pArg2);
    if (nLocal1 > 48)
        return 0;
    int nLocal2 = sub_0000000140E8F300(pArg3);
    if (nLocal2 > 1)
    {
        if (nLocal1 >= pArg4->n18)
            return 0;
    }
    else
        return 0;
    if (!Call_AIUTIL_HasClearApproachToTarget(pArg2, pArg3))
        return 0;
    pArg4->p00 = pArg3;
    pArg4->n18 = nLocal1;
    return 0;
}

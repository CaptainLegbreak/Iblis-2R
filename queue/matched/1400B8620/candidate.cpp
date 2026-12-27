// The Debug build's source for this function (Iblis-2R-Debug 0x140615010) with the calls the Release build inlines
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
namespace dbg_140ADBB90 {
static __forceinline int MonsterUtilTestModeMove(void* pArg1, int nArg2)
{
    return 0;
}

}
struct Object_140615010;
struct Object_140615010_1;
struct Object_140615010_2;
struct UNIT;
struct Object_140615010_2
{
    char _unk0x00[0xC];
};
struct Object_140615010_1
{
    char _unk0x00[0x104];
    unsigned char an104[1];                 // 0x104
};
struct Object_140615010
{
    char _unk0x00[0xC];
};
struct UNIT
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x4];
    unsigned int dwAnimMode;                // 0x0C
};

extern int g_dwBitMasks[];   // 0x0000000141578EC0
extern Object_140615010_2 g_00000001418E5FC0[];   // 0x00000001418E5FC0
extern Object_140615010 g_00000001418E5F00[];   // 0x00000001418E5F00
struct MonsterStats;
MonsterStats* sub_0000000140067150(unsigned char, int);   // 0x0000000140067150
static __forceinline void* Call_sub_0000000140067150(unsigned char a0, int a1) { return (void*)sub_0000000140067150((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int MonsterUtilTestModeMove(void* a0, int a1) { return dbg_140ADBB90::MonsterUtilTestModeMove((void*)a0, a1); }

// 0x00000001400B8620
void* MONSTER_GetAnimRecord(UNIT* pArg1)
{
    if (!pArg1)
        return nullptr;
    if (pArg1->dwUnitType != 1)
        return nullptr;
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    unsigned int nLocal2 = pArg1->dwAnimMode;
    if ((int)nLocal2 >= 16)
        return nullptr;
    if (pArg1->dwClassId == 243 && nLocal2 == 11)
        return &g_00000001418E5F00[6];
    if (pArg1->dwClassId == 333 && nLocal2 == 11)
        return &g_00000001418E5F00[6];
    if (pArg1->dwClassId == 543 && nLocal2 == 10)
        return &g_00000001418E5F00[7];
    if (pArg1->dwClassId == 544 && nLocal2 == 10)
        return &g_00000001418E5F00[7];
    if (pArg1->dwClassId == 570 && nLocal2 == 10)
        return &g_00000001418E5F00[7];
    Object_140615010_1* pLocal3 = (Object_140615010_1*)Call_sub_0000000140067150(nLocal1, UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Monster.cpp", 1010));
    if (!pLocal3)
        return nullptr;
    if (pLocal3->an104[(int)nLocal2 >> 3] & ((unsigned int*)g_dwBitMasks)[(int)(nLocal2 & 7)])
        return &g_00000001418E5F00[(int)nLocal2];
    if (nLocal2 == 0 && MonsterUtilTestModeMove(pArg1, 0))
        return &g_00000001418E5F00[0];
    return &g_00000001418E5FC0[(unsigned long long)pArg1->dwAnimMode];
}

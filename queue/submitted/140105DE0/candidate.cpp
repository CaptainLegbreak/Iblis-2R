// The Debug build's source for this function (Iblis-2R-Debug 0x14062A3E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3830 {
#define D2_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef D2_ASSERT
}
namespace dbg_1409F3E10 {
#define D2_ASSERT(...) ((void)0)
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
    D2_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef D2_ASSERT
#undef DebugTrace
}
struct UNIT;
struct Record_1400C5F30
{
    char _unk0x00[0x4E];
    short an4E[1];                          // 0x4E
    char _unk0x50[0x40];
    int an90[1];                            // 0x90
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char nArg1, int nArg2);   // 0x00000001400C5F30
void MISSILE_SpawnHitBurst(UNIT* pArg1, int nArg2, int nArg3, int nArg4, int nArg5);   // 0x0000000140105A70
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

// 0x0000000140105DE0
int sub_0000000140105DE0(UNIT* pMissile, UNIT* pHitUnit)
{
    unsigned char nVersion = UnitGetGameVersion((UNIT const*)pMissile);
    Record_1400C5F30* pMissilesTxt = sub_00000001400C5F30(nVersion, UnitGetClassEx(pMissile, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0x129f));
    if (!pMissilesTxt)
        return 1;
    MISSILE_SpawnHitBurst(pMissile, pMissilesTxt->an90[0], pMissilesTxt->an90[1], pMissilesTxt->an4E[0], pMissilesTxt->an4E[1]);
    return 1;
}

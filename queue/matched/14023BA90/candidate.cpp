// The Debug build's source for this function (Iblis-2R-Debug 0x1409FDB20) with the calls the Release build inlines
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
struct Coords_14023BA90
{
    int aValues[3];
    int Get(int nField) const { return aValues[nField]; }
};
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
    // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
    // that 0x14024CFD0 never reads and that link-time code generation dropped.
    Coords_14023BA90 tCoords = *(const Coords_14023BA90*)((const char*)hUnit + 4);
    return tCoords.Get(2);
}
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
namespace dbg_140A48A40 {
struct UNIT;

static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
unsigned short sub_000000014022D2B0(unsigned char, unsigned int);   // 0x000000014022D2B0
static __forceinline unsigned short Call_sub_000000014022D2B0(unsigned char a0, int a1) { return (unsigned short)sub_000000014022D2B0((unsigned char)a0, (unsigned int)a1); }

static __forceinline unsigned short sub_0000000140A48A40(UNIT* pArg1)
{
    int nLocal1 = UnitGetClassEx(pArg1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Items\\Items.cpp", 0x137C);
    unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)pArg1);
    return Call_sub_000000014022D2B0(nLocal2, nLocal1);
}

}
struct Object_1409FDB20;
struct UNIT;
struct Object_1409FDB20
{
    int an00[1];                            // 0x00
    char _unk0x04[0x1C];
};

extern Object_1409FDB20 g_000000014163C5D0[];   // 0x000000014163C5D0
struct Unit2D69D0;
void D2COMMON_11013_ConvertMode(Unit2D69D0*, int*, int*, int*);   // 0x000000014024CFD0
// iblis: differs the debug build's source gives it this prototype
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
struct Unit;
Unit* PLAYER_GetWeaponForSkill(Unit*);   // 0x000000014023B720
static __forceinline void* Call_PLAYER_GetWeaponForSkill(UNIT* a0) { return (void*)PLAYER_GetWeaponForSkill((Unit*)a0); }
struct Unit_14023D4E0;
bool sub_000000014023D4E0(Unit_14023D4E0*);   // 0x000000014023D4E0
static __forceinline bool Call_sub_000000014023D4E0(void* a0) { return (bool)sub_000000014023D4E0((Unit_14023D4E0*)a0); }
static __forceinline unsigned short sub_0000000140A48A40(void* a0) { return (unsigned short)dbg_140A48A40::sub_0000000140A48A40((dbg_140A48A40::UNIT*)a0); }

// 0x000000014023BA90
int UNITS_GetFrameBonus(UNIT* pArg1)
{
    int nLocal1 = UnitGetType(pArg1);
    int nLocal2 = UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Units\\Units.cpp", 0x1521);
    unsigned int nLocal3 = UnitGetMode((UNIT const*)pArg1);
    D2COMMON_11013_ConvertMode((Unit2D69D0*)pArg1, &nLocal1, &nLocal2, (int*)&nLocal3);
    void* pLocal4;
    unsigned short nLocal5;
    switch (nLocal1)
    {
    case 0:
        switch ((int)nLocal3)
        {
        case 7:
        case 8:
            pLocal4 = Call_PLAYER_GetWeaponForSkill(pArg1);
            nLocal5 = 0;
            if (pLocal4)
                nLocal5 = sub_0000000140A48A40(pLocal4);
            return (&g_000000014163C5D0[(unsigned long long)(unsigned int)nLocal5])->an00[nLocal2];
        case 15:
        case 16:
            if (Call_sub_000000014023D4E0(pArg1))
            {
                void* pLocal6 = Call_PLAYER_GetWeaponForSkill(pArg1);
                unsigned short nLocal7 = 0;
                if (pLocal6)
                    nLocal7 = sub_0000000140A48A40(pLocal6);
                return (&g_000000014163C5D0[(unsigned long long)(unsigned int)nLocal7])->an00[nLocal2];
            }
            return 0;
        }
        return 0;
        break;
    default:
        return 0;
    }
}

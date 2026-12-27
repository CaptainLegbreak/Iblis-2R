// The Debug build's source for this function (Iblis-2R-Debug 0x140C317D0) with the calls the Release build inlines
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
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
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
namespace dbg_1409F4750 {
static __forceinline void* sub_00000001409F3900(void* a0, void* a1) { return (void*)(unsigned long long)dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)(unsigned long long)a1); }

static __forceinline void* sub_00000001409F4750(void* pArg1)
{
    return sub_00000001409F3900(pArg1, (void*)4);
}

}
namespace dbg_1409F47B0 {
static __forceinline void* sub_00000001409F3900(void* a0, void* a1) { return (void*)(unsigned long long)dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)(unsigned long long)a1); }

static __forceinline void* sub_00000001409F47B0(void* pArg1)
{
    return sub_00000001409F3900(pArg1, (void*)8);
}

}
namespace dbg_1409F65F0 {
struct UNIT
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline unsigned int GetUnitCastId(UNIT* pArg1)
{
    if (!pArg1)
        return -1;
    return pArg1->n12C;
}

}
namespace dbg_140C9D9E0 {
struct Game;
struct D2UnitStrc;
int sub_000000014032E420(Game*, D2UnitStrc*, D2UnitStrc*, bool);   // 0x000000014032E420
static __forceinline int Call_sub_000000014032E420(void* a0, void* a1, void* a2, unsigned char a3, unsigned char a4) { return (int)sub_000000014032E420((Game*)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2, (bool)a3); }

static __forceinline int sub_0000000140C9D9E0(void* pArg1, void* pArg2, void* pArg3)
{
    return Call_sub_000000014032E420(pArg1, pArg2, pArg3, 1, 1);
}

}
struct Object_140C317D0;
struct Object_140C317D0_1;
struct UNIT;
struct Object_140C317D0_1
{
    char _unk0x00[0x170];
    int n170;                               // 0x170
    char _unk0x174[0x17974];
    unsigned char n17AE8;                   // 0x1AA90
};
struct Object_140C317D0
{
    char _unk0x00[0x1AF];
    unsigned char n1AF;                     // 0x1AF
    unsigned char n1B0;                     // 0x1B0
};

int sub_0000000140282080(void*, int, int, int, ...);   // 0x0000000140282080
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_00000001409F4750(void* a0) { return (int)(unsigned long long)dbg_1409F4750::sub_00000001409F4750((void*)a0); }
static __forceinline int sub_00000001409F47B0(void* a0) { return (int)(unsigned long long)dbg_1409F47B0::sub_00000001409F47B0((void*)a0); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
struct Unit_14028FB60;
struct Target_14028FB60;
int sub_000000014028FB60(Unit_14028FB60*, Target_14028FB60 const*);   // 0x000000014028FB60
static __forceinline int Call_sub_000000014028FB60(void* a0, void* a1) { return (int)sub_000000014028FB60((Unit_14028FB60*)a0, (Target_14028FB60 const*)a1); }
static __forceinline int sub_0000000140C9D9E0(void* a0, void* a1, void* a2) { return dbg_140C9D9E0::sub_0000000140C9D9E0((void*)a0, (void*)a1, (void*)a2); }

// 0x0000000140397230
int sub_0000000140397230(Object_140C317D0_1* pArg1, UNIT* pArg2, void* pArg3, UNIT* pArg4, Object_140C317D0* pArg5)
{
    if (!sub_00000001409F47B0(pArg4))
        return 0;
    if (!sub_00000001409F4750(pArg4))
        return 0;
    int nLocal1;
    int nLocal2;
    int nLocal3;
    int nLocal4;
    if (pArg5->n1B0 && !(nLocal4 = pArg1->n170, (nLocal3 = UnitGetType(pArg4), (nLocal2 = UnitGetIdEx(pArg4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Missiles\\MissMode.cpp", 244), (nLocal1 = GetUnitCastId(pArg2), sub_0000000140282080(&pArg1->n17AE8, nLocal1, nLocal2, nLocal3, nLocal4))))))
        return 0;
    if (Call_sub_000000014028FB60(pArg2, pArg4))
        return 0;
    if (pArg3 && !sub_0000000140C9D9E0(pArg1, pArg3, pArg4) && !pArg5->n1AF)
        return 0;
    return 1;
}

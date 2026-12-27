// The Debug build's source for this function (Iblis-2R-Debug 0x140AF4AB0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140502C70 {
static __forceinline void* sub_0000000140502C70(int* pArg1, int* pArg2, int* pArg3)
{
    int* pLocal1;
    if (*pArg1 < *pArg2)
        pLocal1 = pArg2;
    else
    {
        int* pLocal2 = *pArg1 > *pArg3 ? pArg3 : pArg1;
        pLocal1 = pLocal2;
    }
    int* pLocal3 = pLocal1;
    return pLocal3;
}

}
namespace dbg_1409EAAC0 {
static __forceinline int sub_00000001409EAAC0()
{
    return 3;
}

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
namespace dbg_140AF0030 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0030;
struct UNIT;
struct Object_140AF0030
{
    char _unk0x00[0xE];
    short n0E;                              // 0x0E
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0030* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0030(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0030* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0E;
}
#undef BC_ASSERT
}
namespace dbg_140AF0B40 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct UNIT;
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                          // 0x04
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0B40(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    return pLocal1->dwClassId;
}
#undef BC_ASSERT
}
namespace dbg_140AF4810 {
enum class Byte : unsigned char {};
struct Object_140AF4810;
struct Object_140AF4810
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline bool MissileLinkIsValid(Object_140AF4810* pArg1)
{
    return Byte(pArg1->n08) != Byte(0);
}

}
namespace dbg_140AF4980 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF4810;
struct Object_140AF4980;
struct UNIT;
struct Object_140AF4980
{
    char _unk0x00[0x50];
    unsigned char n50;                      // 0x50
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF4980* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline bool MissileLinkIsValid(Object_140AF4810* a0) { return dbg_140AF4810::MissileLinkIsValid((dbg_140AF4810::Object_140AF4810*)a0); }

static __forceinline void* sub_0000000140AF4980(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return nullptr;
    UNIT* pLocal1 = hMissile;
    Object_140AF4980* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return nullptr;
    if (!MissileLinkIsValid((Object_140AF4810*)(&ptMissileData->n50)))
        return nullptr;
    return &ptMissileData->n50;
}
#undef BC_ASSERT
}
namespace dbg_140AF4A70 {
static __forceinline void* sub_0000000140AF4980(void* a0) { return (void*)dbg_140AF4980::sub_0000000140AF4980((dbg_140AF4980::UNIT*)a0); }

static __forceinline bool sub_0000000140AF4A70(void* pObject)
{
    return sub_0000000140AF4980(pObject) != nullptr;
}

}
struct Record_1400C5F30;
struct UNIT;
struct Record_1400C5F30
{
    char _unk0x00[0x1B2];
    unsigned char n1B2;                     // 0x1B2
    char _unk0x1B3[0x15];
    int n1C8;                               // 0x1C8
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
static __forceinline void* sub_0000000140502C70(void* a0, void* a1, void* a2) { return (void*)dbg_140502C70::sub_0000000140502C70((int*)a0, (int*)a1, (int*)a2); }
static __forceinline int sub_00000001409EAAC0() { return dbg_1409EAAC0::sub_00000001409EAAC0(); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct D2UnitStrc;
int MISSILE_EvaluateMissileFormula(unsigned char, D2UnitStrc*, D2UnitStrc*, unsigned int, int, int);   // 0x000000014028D750
static __forceinline int Call_MISSILE_EvaluateMissileFormula(unsigned char a0, void* a1, void* a2, int a3, int a4, int a5) { return (int)MISSILE_EvaluateMissileFormula((unsigned char)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2, (unsigned int)a3, a4, a5); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0B40(void* a0) { return dbg_140AF0B40::sub_0000000140AF0B40((dbg_140AF0B40::UNIT*)a0); }
static __forceinline bool sub_0000000140AF4A70(void* a0) { return dbg_140AF4A70::sub_0000000140AF4A70((void*)a0); }

// 0x0000000140294080
int sub_0000000140294080(UNIT* pArg1, void* pArg2)
{
    int nLocal1 = 0;
    if (sub_0000000140AF4A70(pArg1))
    {
        int nLocal2 = sub_0000000140AF0B40(pArg1);
        unsigned char nLocal3 = UnitGetGameVersion((UNIT const*)pArg1);
        Record_1400C5F30* pLocal4 = sub_00000001400C5F30(nLocal3, nLocal2);
        if (pLocal4)
        {
            int nLocal5 = sub_0000000140AF0030(pArg1);
            int nLocal6 = UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Units\\Missile.cpp", 0xE2E);
            int nLocal7 = pLocal4->n1C8;
            unsigned char nLocal8 = UnitGetGameVersion((UNIT const*)pArg1);
            int nLocal9 = Call_MISSILE_EvaluateMissileFormula(nLocal8, pArg1, pArg2, nLocal7, nLocal6, nLocal5);
            if (nLocal9 > 0)
                nLocal1 = nLocal9;
            else
                nLocal1 = pLocal4->n1B2;
        }
        int nLocal10 = sub_00000001409EAAC0();
        int nLocal11 = 1;
        nLocal1 = *(int*)sub_0000000140502C70(&nLocal1, &nLocal11, &nLocal10);
    }
    return nLocal1;
}

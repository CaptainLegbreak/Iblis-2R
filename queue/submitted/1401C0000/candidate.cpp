// The Debug build's source for this function (Iblis-2R-Debug 0x14084D8D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_14040F460 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
#define DebugTrace(...) ((void)0)

static __forceinline int sub_000000014040F460(int nArg1, int nArg2, int d, void* pArg4, int nArg5)
{
    BC_ASSERT_TEXT(d, "d != 0");
    if (!d)
    {
        return 0;
    }
    if (nArg1 > 0x100000)
    {
        if (d > nArg1 >> 4)
        {
            void* pLocal1 = (void*)(long long)nArg1;
            void* pLocal2 = (void*)(long long)nArg2;
            void* pLocal3 = (void*)(long long)d;
            return (int)((long long)pLocal1 * (long long)pLocal2 / (long long)pLocal3);
        }
        else
        {
            return (int)(nArg1 / d * nArg2);
        }
    }
    else
    {
        if (nArg2 > 0x10000)
        {
            if (d > nArg2 >> 4)
            {
                void* pLocal4 = (void*)(long long)nArg1;
                void* pLocal5 = (void*)(long long)nArg2;
                void* pLocal6 = (void*)(long long)d;
                return (int)((long long)pLocal4 * (long long)pLocal5 / (long long)pLocal6);
            }
            else
            {
                return (int)(nArg2 / d * nArg1);
            }
        }
    }
    void* pLocal7 = (void*)(long long)nArg1;
    void* pLocal8 = (void*)(long long)nArg2;
    if ((long long)pLocal7 * (long long)pLocal8 != (long long)(nArg1 * nArg2))
    {
        DebugTrace("Overflow Error:  a:%d  b:%d  d:%d  FILE:%s  LINE:%d", nArg1, nArg2, d, pArg4, nArg5);
        BC_ASSERT_TEXT((long long)pLocal7 * (long long)pLocal8 != (long long)(nArg1 * nArg2), "a64 * b64 != (int64_t)(a * b)");
    }
    return (int)(nArg1 * nArg2 / d);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F4E40 {
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;

struct UNIT
{
    unsigned char pad0[0x88];
    D2StatListExStrc* pStatListEx;
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->pStatListEx;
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
namespace dbg_140912380 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct ItemStatCostTxt;
struct D2StatListExStrc;
enum GameVersion : unsigned char;

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
static __forceinline GameVersion UNITS_GetDataSet(const UNIT* a0) { return (GameVersion)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
static __forceinline ItemStatCostTxt* Call_sub_00000001400DD5D0(GameVersion a0, int a1) { return (ItemStatCostTxt*)sub_00000001400DD5D0((unsigned char)a0, a1); }
struct StatList;
struct StatRecord;
int sub_000000014020BB70(StatList*, int, StatRecord*);   // 0x000000014020BB70
static __forceinline int Call_sub_000000014020BB70(D2StatListExStrc* a0, int a1, ItemStatCostTxt* a2) { return (int)sub_000000014020BB70((StatList*)a0, a1, (StatRecord*)a2); }

static __forceinline int StatsGetCurrentStat(UNIT* hUnit, int nStat, unsigned short nLayer)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    D2StatListExStrc* ptList = UNITS_GetStatListEx(hUnit);
    if (!ptList)
        return 0;
    GameVersion ver = UNITS_GetDataSet(hUnit);
    ItemStatCostTxt* ptData = Call_sub_00000001400DD5D0(ver, nStat);
    BC_ASSERT(ptData);
    if (!ptData)
        return 0;
    int nStatAndLayer = (nStat << 16) + (nLayer & 0xFFFF);
    return Call_sub_000000014020BB70(ptList, nStatAndLayer, ptData);
}
#undef BC_ASSERT
}
struct Object_14084D8D0;
struct UNIT;
struct Object_14084D8D0
{
    char _unk0x00[0x284];
    unsigned char n284;                     // 0x284
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
static __forceinline void* sub_000000014040F460(int a0, int a1, int a2, void* a3, int a4) { return (void*)(unsigned long long)dbg_14040F460::sub_000000014040F460(a0, a1, a2, (void*)a3, a4); }
static __forceinline int StatsGetCurrentStat(void* a0, int a1, unsigned short a2) { return dbg_140912380::StatsGetCurrentStat((dbg_140912380::UNIT*)a0, a1, (unsigned short)a2); }

// non-original: `__restrict` on the low value says what link-time code generation knew. Proof that nothing else here overlaps it: the function
// has one call, 0x1401CC5CD in 0x1401CBD30, and its address is taken nowhere in the image. That call passes the addresses of two separate
// 4-byte locals of the caller, [rsp+68h] and [rsp+6Ch]. The caller hands these addresses only to this function and to its twin right
// beside it (0x1401CC5B9 and 0x1401CC5CD), and neither keeps them, so the skill text's object and the callees can't reach them.
// 0x00000001401C0000
void sub_00000001401C0000(Object_14084D8D0* pArg1, int* __restrict pArg2, int* pArg3)
{
    if (!pArg1 || pArg1->n284 != 2)
        return;
    int nLocal1 = StatsGetCurrentStat(Call_sub_000000014006B290(sub_0000000140367E00()), 330, 0);
    if (nLocal1 != 0)
    {
        int nLocal2 = (int)sub_000000014040F460(*pArg2, nLocal1, 100, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\SkillDesc.cpp", 109);
        int nLocal3 = *pArg2;
        *pArg2 = nLocal3 + nLocal2;
        int nLocal4 = (int)sub_000000014040F460(*pArg3, nLocal1, 100, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\UI\\SkillDesc.cpp", 110);
        int nLocal5 = *pArg3;
        *pArg3 = nLocal5 + nLocal4;
    }
}

// The Debug build's source for this function (Iblis-2R-Debug 0x140E82C40) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_1409F3A00 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409F3A00;
struct Object_1409F3A00
{
    char _unk0x00[0x124];
    int n124;                               // 0x124
};

static __forceinline void sub_00000001409F3A00(void* hUnit, int nArg2, int nArg3)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return;
    if (nArg3 != 0)
    {
        ((Object_1409F3A00*)hUnit)->n124 |= nArg2;
        return;
    }
    ((Object_1409F3A00*)hUnit)->n124 &= ~nArg2;
}
#undef BC_ASSERT
}
namespace dbg_1409F4720 {
struct UNIT;

static __forceinline void sub_00000001409F3A00(void* a0, int a1, int a2) { dbg_1409F3A00::sub_00000001409F3A00((void*)a0, a1, a2); }

static __forceinline void sub_00000001409F4720(UNIT* pArg1, int nArg2)
{
    sub_00000001409F3A00(pArg1, 2, nArg2);
}

}
struct UNIT;
struct Object_140E82C40;
struct Object_140E82C40_1;
struct Object_140E82C40_2;
struct Object_140E82C40_3;
struct Object_140E82C40_4;
struct Object_140E82C40
{
    char _unk0x00[0x106];
    unsigned char n106;                 // 0x106
};
struct Object_140E82C40_1
{
    char _unk0x00[0xE0];
    unsigned char aE0[30];
    unsigned char aFE[1];
};
struct Object_140E82C40_2
{
    char _unk0x00[0xC];
    int n0C;                            // 0x0C
};
struct Object_140E82C40_3
{
    char _unk0x00[0x85];
    unsigned char n85;                  // 0x85
};
struct Object_140E82C40_4
{
    unsigned char n00;                  // 0x00
};

static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
static __forceinline void sub_00000001409F4720(UNIT* a0, int a1) { dbg_1409F4720::sub_00000001409F4720((dbg_1409F4720::UNIT*)a0, a1); }
struct D2UnitStrc;
void sub_0000000140237A30(D2UnitStrc*);   // 0x0000000140237A30
static __forceinline void Call_sub_0000000140237A30(UNIT* a0) { sub_0000000140237A30((D2UnitStrc*)a0); }
struct D2TxtRecord_0000000140254330;
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned int);   // 0x0000000140254330
static __forceinline void* Call_sub_0000000140254330(unsigned char a0, int a1) { return (void*)sub_0000000140254330((unsigned char)a0, (unsigned int)a1); }

// 0x000000014038D1E0
void sub_000000014038D1E0(Object_140E82C40* pArg1, Object_140E82C40_2* pArg2)
{
    unsigned short nLocal1 = (unsigned short)UnitGetMode((UNIT const*)pArg2);
    if (nLocal1 == 1)
    {
        int nLocal2 = UnitGetClassEx((UNIT*)pArg2, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Objects\\ObjMode.cpp", 166);
        unsigned char nLocal3 = pArg1->n106;
        Object_140E82C40_1* pLocal4 = (Object_140E82C40_1*)Call_sub_0000000140254330(nLocal3, nLocal2);
        if (pLocal4->aFE[2])
        {
            pArg2->n0C = 2;
            int nLocal5 = UnitGetClassEx((UNIT*)pArg2, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Objects\\ObjMode.cpp", 170);
            unsigned char nLocal6 = pArg1->n106;
            void* pLocal7 = &((Object_140E82C40_3*)Call_sub_0000000140254330(nLocal6, nLocal5))->n85;
            unsigned long long nLocal8 = (unsigned long long)UnitGetMode((UNIT const*)pArg2);
            sub_00000001409F4720((UNIT*)pArg2, ((Object_140E82C40_4*)((char*)pLocal7 + nLocal8))->n00);
            if (!pLocal4->aE0[2])
            {
                Call_sub_0000000140237A30((UNIT*)pArg2);
            }
        }
    }
}

// The Debug build's source for this function (Iblis-2R-Debug 0x1404F2B20) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1403341C0 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000141C780F0;   // 0x0000000141C780F0

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_0000000141C780F0;
}

}
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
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
struct D2ClientGlobalsStrc;
struct D2DrlgActStrc;
struct Object_1404F2B20;
struct ROOM;
struct UNIT;
#pragma pack(push, 1)
struct Object_1404F2B20
{
    char _unk0x00[0x1];
    unsigned short n01;                     // 0x01
    unsigned short n03;                     // 0x03
    unsigned char n05;                      // 0x05
};
#pragma pack(pop)
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x9CF];
    unsigned char n9CF;                     // 0x9CF
};

struct Holder_1401F80B0;
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
static __forceinline D2ClientGlobalsStrc* sub_00000001403341C0() { return (D2ClientGlobalsStrc*)dbg_1403341C0::GetGlobalInitParams(); }
static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
struct Container23C950;
struct Previous23C950;
void sub_00000001401F77E0(unsigned char, Container23C950*, int, int, int, Previous23C950*);   // 0x00000001401F77E0
static __forceinline void Call_sub_00000001401F77E0(unsigned char a0, void* a1, int a2, int a3, int a4, void* a5) { sub_00000001401F77E0((unsigned char)a0, (Container23C950*)a1, a2, a3, a4, (Previous23C950*)a5); }
static __forceinline unsigned char UNITS_GetDataSet(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

// 0x00000001400DE430
void sub_00000001400DE430(Object_1404F2B20* pArg1)
{
    Object_1404F2B20* pLocal1 = pArg1;
    unsigned short nLocal2 = pLocal1->n01;
    unsigned short nLocal3 = pLocal1->n03;
    (void)((*(D2DrlgActStrc**)&g_0000000141C790A8) || (_wassert((wchar_t const*)L"ghAct", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Game\\SCmd.cpp", 0x55E), 0));
    unsigned char nLocal4 = sub_00000001403341C0()->n9CF;
    UNIT* pLocal5 = Call_sub_000000014006B290(sub_0000000140367E00());
    ROOM* pLocal6;
    if (pLocal5)
    {
        pLocal6 = Call_UNITS_GetRoom(pLocal5);
        nLocal4 = UNITS_GetDataSet((UNIT const*)pLocal5);
    }
    else
        pLocal6 = nullptr;
    Call_sub_00000001401F77E0(nLocal4, (*(D2DrlgActStrc**)&g_0000000141C790A8), pLocal1->n05, nLocal2, nLocal3, pLocal6);
}

#include "D2Assert.h"
#include <string.h>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14006B290
{

struct UnitHashTable_140067470;
struct Unit;
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

// The player in one of the eight places, or null when the place is empty.
// 0x000000014006B290
static __declspec(noinline) Unit* sub_000000014006B290(unsigned int nPlace)
{
    if (nPlace >= 8)
        return nullptr;
    const int nUnitId = g_0000000141C79000[nPlace];
    if (nUnitId == -1)
        return nullptr;
    return sub_0000000140067470(g_0000000141DCF310, nUnitId & 0x7F, nUnitId, 0);
}

template<class A0> __forceinline Unit* Call(A0&& a0)
{
    return sub_000000014006B290((unsigned int)a0);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140180A70
{

struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
struct Path{unsigned short reserved0,x,reserved4,y;char gap8[8];int staticX,staticY;};struct D2UnitStrc{unsigned type;char gap4[0x34];Path*path;};
void sub_0000000140180980(D2UnitStrc*,int*,int*); // 0x140180980
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?u->path->x:0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?u->path->y:0;}}
// non-original observed D2UnitStrc prefix view for canonical076480 opaque Room-labelled result; declaration retains verified tree, caller proves type/path use.
// 0x140180A70
static __declspec(noinline) int sub_0000000140180A70(D2UnitStrc*u,int*outX,int*outY){auto target=reinterpret_cast<D2UnitStrc*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));if(target){*outX=X(target);*outY=Y(target);}else{D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;unsigned short x;memcpy(&x,&path->staticX,2);*outX=x;unsigned short y;memcpy(&y,reinterpret_cast<const char*>(&path->staticX)+2,2);*outY=y;}if(!*outX||!*outY)sub_0000000140180980(u,outX,outY);return 1;}

template<class A0, class A1, class A2> __forceinline int Call(A0&& a0, A1&& a1, A2&& a2)
{
    return sub_0000000140180A70((D2UnitStrc*)a0, (int*)a1, (int*)a2);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140523CE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1405319C0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_1405319C0
{
    char aData[0xB8];
};
struct Array_1405319C0
{
    Element_1405319C0 m_data[8];
    Element_1405319C0& operator[](unsigned long long n);
};

__forceinline Element_1405319C0& Array_1405319C0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 8, "n < N", "n", sub_0000000140334FE0, n, 8);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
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
namespace dbg_140336690 {
enum class Byte : unsigned char {};
struct D2ClientGlobalsStrc
{
    char _unk0x00[0xDCC];
    unsigned char nDCC;                     // 0xDCC
};

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams() { return (D2ClientGlobalsStrc*)dbg_1403341C0::GetGlobalInitParams(); }

static __forceinline bool sub_0000000140336690()
{
    return 0;
}

}
namespace dbg_140336790 {
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
static __forceinline bool sub_0000000140336690() { return dbg_140336690::sub_0000000140336690(); }

static __forceinline bool sub_0000000140336790()
{
    return sub_0000000140336690() || (*(bool*)&g_0000000141DCF25F);
}

}
namespace dbg_1403682C0 {
struct Object_1403682C0;
struct Object_1403682C0
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
};

extern unsigned char g_0000000149D2C143;   // 0x0000000141DCF2EF
// iblis: differs the debug build's source gives it this type
extern int g_0000000141DD231C;   // 0x0000000141DD231C
extern int g_0000000141DD2398;   // 0x0000000141DD2398
extern int g_0000000141DD2374;   // 0x0000000141DD2374
static __forceinline bool sub_0000000140336790() { return dbg_140336790::sub_0000000140336790(); }

static __forceinline unsigned short sub_00000001403682C0()
{
    Object_1403682C0 tLocal1 = {};
    if (g_0000000141DD231C != 0)
        tLocal1.n01 = 1;
    if (g_0000000141DD2398 != 0 && (sub_0000000140336790() || !g_0000000149D2C143))
        tLocal1.n01 = 1;
    if (g_0000000141DD2374 != 0)
        tLocal1.n00 = 1;
    return *(unsigned short*)&tLocal1;
}

}
namespace dbg_14048CD30 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_14048CD30
{
    char aData[0x10];
};
struct Array_14048CD30
{
    Element_14048CD30 m_data[8];
    Element_14048CD30& operator[](unsigned long long n);
};

__forceinline Element_14048CD30& Array_14048CD30::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 8, "n < N", "n", sub_0000000140334FE0, n, 8);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140489010 {
struct Object_140489010;
struct Object_140489010
{
    char _unk0x00[0x1];
    unsigned char n01;                      // 0x01
};

extern char g_0000000149D56C50[];   // 0x0000000141D22FE0
// iblis: differs the debug build's source gives it this type
static __forceinline void* sub_000000014048CD30(void* a0, void* a1) { return (void*)&((dbg_14048CD30::Array_14048CD30*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline void sub_0000000140489010(int nArg1)
{
    ((Object_140489010*)sub_000000014048CD30(g_0000000149D56C50, (void*)(unsigned long long)(unsigned int)nArg1))->n01 = 0;
}

}
namespace dbg_140521330 {
struct Object_140521330;
struct Object_140521330
{
    char _unk0x00[0x1C];
    int n1C;                            // 0x1C
    char _unk0x20[0x4];
    int n24;                            // 0x24
    int n28;                            // 0x28
    char _unk0x2C[0x1C];
    int n48;                            // 0x48
    int n4C;                            // 0x4C
};

static __forceinline void sub_0000000140521330(Object_140521330* pArg1)
{
    pArg1->n48 = 0;
    pArg1->n1C = -1;
    pArg1->n24 = -1;
    pArg1->n28 = -1;
    pArg1->n4C = 0;
}

}
namespace dbg_140536C90 {
extern int g_0000000149DC7280;   // 0x0000000141DEBB30

static __forceinline int sub_0000000140536C90()
{
    return g_0000000149DC7280;
}

}
namespace dbg_140536CA0 {
extern int g_0000000149DC7284;   // 0x0000000141DEBB34

static __forceinline int sub_0000000140536CA0()
{
    return g_0000000149DC7284;
}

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
struct Element_1405319C0;
struct Object_140520240;
struct Object_140521330;
struct UNIT;
struct Object_140523CE0;
struct Object_140523CE0_1;
struct Object_140523CE0
{
    char _unk0x00[0xD28];
    unsigned char n1950;                // 0x1950
};
struct Object_140523CE0_1
{
    char _unk0x00[0x20];
    unsigned char n20;                  // 0x20
};

struct Array_1405319C0
{
    __forceinline Element_1405319C0& operator[](unsigned long long a0) { return *(Element_1405319C0*)&((dbg_1405319C0::Array_1405319C0*)this)->operator[]((unsigned long long)a0); }
    void* _unk0x00[1];
};
extern int g_0000000149D2BB08;   // 0x0000000141C79064
static __forceinline bool sub_0000000140336790() { return dbg_140336790::sub_0000000140336790(); }
static __forceinline unsigned short sub_00000001403682C0() { return (unsigned short)dbg_1403682C0::sub_00000001403682C0(); }
void sub_0000000140368350(void*, void*);   // 0x000000014006EE00
// iblis: differs the debug build's source gives it this prototype
struct Unit;
static __forceinline Unit* Ask_sub_000000014006B290(unsigned int a0) { return (Unit*)::Known_14006B290::Call(a0); }
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)Ask_sub_000000014006B290((unsigned int)a0); }
static __forceinline void sub_0000000140489010(int a0) { dbg_140489010::sub_0000000140489010(a0); }
int sub_00000001400DBBC0(void*, int, int, int, unsigned short);   // 0x00000001400DBBC0
// iblis: differs the debug build's source gives it this prototype
struct Registry_1400BD800;
bool sub_00000001400BFB10(Registry_1400BD800*, int);   // 0x00000001400BFB10
static __forceinline bool Call_sub_00000001400BFB10(Object_140520240* a0, int a1) { return (bool)sub_00000001400BFB10((Registry_1400BD800*)a0, a1); }
static __forceinline void sub_0000000140521330(Object_140521330* a0) { dbg_140521330::sub_0000000140521330((dbg_140521330::Object_140521330*)a0); }
static __forceinline int sub_0000000140536C90() { return dbg_140536C90::sub_0000000140536C90(); }
static __forceinline int sub_0000000140536CA0() { return dbg_140536CA0::sub_0000000140536CA0(); }
struct D2UnitStrc;
static __forceinline int Ask_sub_0000000140180A70(D2UnitStrc* a0, int* a1, int* a2) { return (int)::Known_140180A70::Call(a0, a1, a2); }
static __forceinline int Call_sub_0000000140180A70(UNIT* a0, int* a1, int* a2) { return (int)Ask_sub_0000000140180A70((D2UnitStrc*)a0, (int*)a1, (int*)a2); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

// 0x00000001400C1900
void sub_00000001400C1900(Object_140523CE0* pArg1, unsigned int nArg2)
{
    sub_0000000140489010(nArg2);
    if (!g_0000000149D2BB08)
    {
        return;
    }
    void* pLocal1 = &pArg1->n1950;
    Object_140523CE0_1* pLocal2 = (Object_140523CE0_1*)&((Array_1405319C0*)pLocal1)->operator[]((unsigned long long)nArg2);
    void* pLocal3 = Call_sub_000000014006B290(nArg2);
    if (!UnitGetType((UNIT*)pLocal3))
    {
        int nLocal4;
        int nLocal5;
        if (sub_0000000140336790())
        {
            Call_sub_0000000140180A70((UNIT*)pLocal3, &nLocal4, &nLocal5);
        }
        else
        {
            nLocal4 = sub_0000000140536C90();
            nLocal5 = sub_0000000140536CA0();
            sub_0000000140368350(&nLocal4, &nLocal5);   // 0x000000014006EE00
        }
        unsigned short nLocal6 = sub_00000001403682C0();
        int nLocal7 = pLocal2->n20 ? 2 : 5;
        sub_00000001400DBBC0(pLocal3, nLocal7, nLocal4, nLocal5, nLocal6);
    }
    sub_0000000140521330((Object_140521330*)pLocal2);
    Call_sub_00000001400BFB10((Object_140520240*)pArg1, nArg2);
}

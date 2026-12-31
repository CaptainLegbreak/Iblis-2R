// The Debug build's source for this function (Iblis-2R-Debug 0x1406317F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <string.h>
#include <new>
extern "C" float __cdecl ceilf(float);   // 0x0000000141518C38
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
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
namespace dbg_1404200A0 {
static __forceinline float bcAbs(float fArg1)
{
    return ceilf(fArg1);
}

}
namespace dbg_140AF0670 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0670;
struct UNIT;
struct Object_140AF0670
{
    char _unk0x00[0x14];
    float f14;                              // 0x14
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0670* pMonsterData;         // 0x10
};

static __forceinline float sub_00000001404200A0(float a0) { return dbg_1404200A0::bcAbs(a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int MISSILE_GetFramesLeft(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0670* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return (int)sub_00000001404200A0(ptMissileData->f14 / 4e+01f);
}
#undef BC_ASSERT
}
namespace dbg_140AF0A60 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0A60;
struct UNIT;
struct Object_140AF0A60
{
    char _unk0x00[0x10];
    short n10;                              // 0x10
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0A60* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int MISSILE_GetFramesLeft(UNIT const* a0) { return dbg_140AF0670::MISSILE_GetFramesLeft((dbg_140AF0670::UNIT*)a0); }

static __forceinline int sub_0000000140AF0A60(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0A60* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    int nLeft = MISSILE_GetFramesLeft((UNIT const*)hMissile);
    return ptMissileData->n10 - nLeft;

}
#undef BC_ASSERT
}
namespace dbg_140AF0840 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0840;
struct UNIT;
struct Object_140AF0840
{
    char _unk0x00[0x18];
    int n18;                                // 0x18
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0840* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void sub_0000000140AF0840(UNIT* hMissile, int nArg2)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return;
    UNIT* pLocal1 = hMissile;
    Object_140AF0840* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return;
    ptMissileData->n18 = nArg2;
}
#undef BC_ASSERT
}
namespace dbg_140AF0910 {
static __forceinline int sub_0000000140AF0A60(void* a0) { return dbg_140AF0A60::sub_0000000140AF0A60((dbg_140AF0A60::UNIT*)a0); }
static __forceinline void sub_0000000140AF0840(void* a0, int a1) { dbg_140AF0840::sub_0000000140AF0840((dbg_140AF0840::UNIT*)a0, a1); }

static __forceinline void sub_0000000140AF0910(void* pHandler)
{
    sub_0000000140AF0840(pHandler, sub_0000000140AF0A60(pHandler));
}

}
namespace dbg_1406315F0 {
struct UNIT;

struct Object140107760;
// non-original: noalias, link-time code generation knew that the callee doesn't keep the address of a local that it is given.
__declspec(noalias) void MISSILE_CltDoCommon(Object140107760*, float);   // 0x000000014010EBA0
static __forceinline void Call_MISSILE_CltDoCommon(void* a0, float a1) { MISSILE_CltDoCommon((Object140107760*)a0, a1); }
struct Unit;
Unit* sub_000000014010E380(Unit*);   // 0x000000014010E380
// iblis: differs the same record under this unit's own type name
static __forceinline void* Call_sub_000000014010E380(void* a0) { return (void*)sub_000000014010E380((Unit*)a0); }
struct Unit;
void sub_0000000140246AF0(Unit*, Unit*);   // 0x0000000140246AF0
static __forceinline void Call_sub_0000000140246AF0(UNIT* a0, UNIT* a1) { sub_0000000140246AF0((Unit*)a0, (Unit*)a1); }
static __forceinline void sub_0000000140AF0910(void* a0) { dbg_140AF0910::sub_0000000140AF0910((void*)a0); }

static __forceinline void sub_00000001406315F0(UNIT* pArg1, float fArg2)
{
    UNIT* pLocal1 = (UNIT*)Call_sub_000000014010E380(pArg1);
    if (pLocal1)
        Call_sub_0000000140246AF0(pArg1, pLocal1);
    sub_0000000140AF0910(pArg1);
    Call_MISSILE_CltDoCommon(pArg1, fArg2);
}

}
namespace dbg_140631CB0 {
static __forceinline bool sub_0000000140631CB0(void* pArg1)
{
    return false;
}

}
namespace dbg_140638740 {
static __forceinline void* sub_0000000140638740(void* pValue)
{
    return pValue;
}

}
namespace dbg_140335550 {
static __forceinline void* sub_0000000140335550(void* pUnused0, void* pValue)
{
    return pValue;
}

}
namespace dbg_140638090 {
struct Object_14034C9D0;
struct Object_14034C9D0
{
    char _unk0x00[0x8];
};

static __forceinline void* sub_0000000140638740(void* a0) { return (void*)dbg_140638740::sub_0000000140638740((void*)a0); }

static __forceinline void* sub_0000000140638090(Object_14034C9D0* pArg1, void* pArg2)
{
    *pArg1 = *(Object_14034C9D0*)sub_0000000140638740(pArg2);
    return pArg1;
}

}
namespace dbg_140638C80 {
extern void* g_0000000145C59E10[];

static __forceinline void** sub_0000000140638C80(void** pThis)
{
    *pThis = g_0000000145C59E10;
    return pThis;
}

}
namespace dbg_140638BE0 {
struct sub_0000000140638BE0_Base
{
    void* pVTable;                                   // +0x00

    __forceinline sub_0000000140638BE0_Base() { dbg_140638C80::sub_0000000140638C80((void**)this); }
};

extern void* g_0000000145C59F10[];

struct sub_0000000140638BE0_Object : sub_0000000140638BE0_Base
{
    sub_0000000140638BE0_Object();
};

__forceinline sub_0000000140638BE0_Object::sub_0000000140638BE0_Object()
{
    pVTable = g_0000000145C59F10;
}

}
namespace dbg_140638020 {
struct Object_140337970;
struct Object_140337970
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
};

extern void* g_0000000141630518[];   // 0x0000000141630518
static __forceinline void sub_0000000140638090(void* a0, void* a1) { dbg_140638090::sub_0000000140638090((dbg_140638090::Object_14034C9D0*)a0, (void*)a1); }
static __forceinline void* sub_0000000140638740(void* a0) { return (void*)dbg_140638740::sub_0000000140638740((void*)a0); }
static __forceinline void sub_0000000140638BE0(void* a0) { new (Rel_Place(), (void*)a0) dbg_140638BE0::sub_0000000140638BE0_Object(); }

static __forceinline void* sub_0000000140638020(Object_140337970* pArg1, void* pArg2)
{
    sub_0000000140638BE0(pArg1);
    void* pLocal1 = &pArg1->n08;
    sub_0000000140638090(pLocal1, sub_0000000140638740(pArg2));
    pArg1->p00 = g_0000000141630518;
    return pArg1;
}

}
namespace dbg_1406381E0 {
static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void sub_0000000140638020(void* a0, void* a1) { dbg_140638020::sub_0000000140638020((dbg_140638020::Object_140337970*)a0, (void*)a1); }
static __forceinline void* sub_0000000140638740(void* a0) { return (void*)dbg_140638740::sub_0000000140638740((void*)a0); }

static __forceinline void sub_00000001406381E0(void* pArg1, void* pArg2)
{
    void* pLocal1 = sub_0000000140335550((void*)16, pArg1);
    void* pLocal2 = sub_0000000140638740(pArg2);
    sub_0000000140638020(pLocal1, pLocal2);
}

}
namespace dbg_140638540 {
struct Object_140350270;
struct Object_140350270_1;
struct Object_140350270
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    unsigned char n10;                  // 0x10
    char _unk0x11[0x7];
};
struct Object_140350270_1
{
    long long _unk0x00[3];
};

static __forceinline void* sub_0000000140638540(void* pArg1)
{
    Object_140350270 tLocal1;
    tLocal1.p00 = (void*)16;
    tLocal1.p08 = (void*)8;
    tLocal1.n10 = 1;
    *(Object_140350270_1*)pArg1 = *(Object_140350270_1*)(&tLocal1);
    return pArg1;
}

}
namespace dbg_140638730 {
static __forceinline void* sub_0000000140638730(void* pValue)
{
    return pValue;
}

}
namespace dbg_1406387E0 {
static __forceinline void* sub_00000001406387E0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140638D20 {
struct Object_140355080;
struct Object_140355080_1;
struct Object_140355080_2;
struct Object_140355080_1
{
    char _unk0x00[0x8];
};
struct Object_140355080_2
{
    Object_140355080_1 t00;                 // 0x00
};
struct Object_140355080
{
    Object_140355080_1 t00;                 // 0x00
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_00000001406387E0(void* a0) { return (void*)dbg_1406387E0::sub_00000001406387E0((void*)a0); }

static __forceinline void* sub_0000000140638D20(Object_140355080* pArg1, void* pArg2)
{
    pArg1->t00 = ((Object_140355080_2*)sub_00000001406387E0(pArg2))->t00;
    pArg1->n08 = 1;
    return pArg1;
}

}
namespace dbg_140638760 {
static __forceinline void* sub_0000000140638730(void* a0) { return (void*)dbg_140638730::sub_0000000140638730((void*)a0); }
static __forceinline void* sub_0000000140638D20(void* a0, void* a1) { return (void*)dbg_140638D20::sub_0000000140638D20((dbg_140638D20::Object_140355080*)a0, (void*)a1); }

static __forceinline void* sub_0000000140638760(void* pArg1, void* pArg2)
{
    sub_0000000140638D20(pArg1, sub_0000000140638730(pArg2));
    return pArg1;
}

}
namespace dbg_140638A90 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_0000000140638A90(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_14063A0A0 {
static __forceinline bool sub_000000014063A0A0(void* pArg1)
{
    return (((long long*)pArg1)[0] & 1) != 0;
}

}
namespace dbg_140639ED0 {
static __forceinline bool sub_000000014063A0A0(void* a0) { return dbg_14063A0A0::sub_000000014063A0A0((void*)a0); }

static __forceinline void* sub_0000000140639ED0(void* pArg1)
{
    return sub_000000014063A0A0(pArg1) ? (void*)(((long long*)pArg1)[0] & 0xFFFFFFFFFFFFFFFEULL) : pArg1;
}

}
namespace dbg_14063A240 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline void sub_000000014063A240(long long* pArg1, long long nArg2)
{
    BC_ASSERT_TEXT(!(nArg2 & 1), "(uintptr_t(p) & 1) == 0");
    pArg1[0] = nArg2 | 1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1403453F0 {
extern void* g_0000000145B90A30[];

static __forceinline void** sub_00000001403453F0(void** pThis)
{
    *pThis = g_0000000145B90A30;
    return pThis;
}

}
namespace dbg_1436E8A00 {
struct sub_00000001436E8A00_Base
{
    void* pVTable;                                   // +0x00

    __forceinline sub_00000001436E8A00_Base() { dbg_1403453F0::sub_00000001403453F0((void**)this); }
};

extern void* g_0000000148249340[];

struct sub_00000001436E8A00_Object : sub_00000001436E8A00_Base
{
    sub_00000001436E8A00_Object();
};

__forceinline sub_00000001436E8A00_Object::sub_00000001436E8A00_Object()
{
    pVTable = g_0000000148249340;
}

}
namespace dbg_1436E8960 {
struct Allocator_1436E8960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_1436E8960 : Allocator_1436E8960
{
    __forceinline DefaultAllocator_1436E8960() { new (Rel_Place(), (void*)this) dbg_1436E8A00::sub_00000001436E8A00_Object(); }
};

extern DefaultAllocator_1436E8960 g_000000014B07C1F0;

namespace bc {
Allocator_1436E8960* AllocatorInstance();
}

static __forceinline Allocator_1436E8960* bc::AllocatorInstance()
{
    static Allocator_1436E8960* volatile s_pAllocator = new (&g_000000014B07C1F0) DefaultAllocator_1436E8960();
    return s_pAllocator;
}

}
namespace dbg_140639DB0 {
typedef void (*Fn_1414CBC90)(void*, void*);
struct Object_1414CBC90;
struct Object_1414CBC90
{
    char _unk0x00[0x20];
    Fn_1414CBC90 p20;                       // 0x20
};
struct IAllocator_415AEB00
{
    Object_1414CBC90* pVtbl;                // 0x00
};

static __forceinline void* sub_0000000140639ED0(void* a0) { return (void*)dbg_140639ED0::sub_0000000140639ED0((void*)a0); }
static __forceinline bool sub_000000014063A0A0(void* a0) { return dbg_14063A0A0::sub_000000014063A0A0((void*)a0); }
static __forceinline void sub_000000014063A240(void* a0, void* a1) { dbg_14063A240::sub_000000014063A240((long long*)a0, (long long)(unsigned long long)a1); }
class bc
{
public:
    static __forceinline IAllocator_415AEB00* AllocatorInstance() { return (IAllocator_415AEB00*)dbg_1436E8960::bc::AllocatorInstance(); }
};

static __forceinline void sub_0000000140639DB0(void* pArg1)
{
    if (sub_000000014063A0A0(pArg1))
    {
        IAllocator_415AEB00* pLocal1 = bc::AllocatorInstance();
        Fn_1414CBC90 pLocal2 = pLocal1->pVtbl->p20;
        void* pLocal3 = sub_0000000140639ED0(pArg1);
        pLocal2(pLocal1, pLocal3);
    }
    sub_000000014063A240(pArg1, nullptr);
}

}
namespace dbg_140639320 {
struct sub_0000000140639320_Object
{
    void* pValue;                                    // +0x00
};

static __forceinline void sub_0000000140639DB0(void* a0) { dbg_140639DB0::sub_0000000140639DB0((void*)a0); }

static __forceinline void sub_0000000140639320(sub_0000000140639320_Object* pObject)
{
    sub_0000000140639DB0(pObject->pValue);
}

}
namespace dbg_140639020 {
struct Object_140356580;
struct Object_140356580
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_0000000140639320(void* a0) { dbg_140639320::sub_0000000140639320((dbg_140639320::sub_0000000140639320_Object*)a0); }

static __forceinline void sub_0000000140639020(Object_140356580* pArg1)
{
    if (pArg1->n08 != 0)
        sub_0000000140639320(&pArg1->n00);
}

}
namespace dbg_1406399A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct IAllocator_415AEB00;
struct Interface_1414CB5E0
{
    virtual void vf0();
    virtual void* vf1(void*, int);
};

static __forceinline void sub_000000014063A240(void* a0, void* a1) { dbg_14063A240::sub_000000014063A240((long long*)a0, (long long)(unsigned long long)a1); }
namespace bc {
static __forceinline IAllocator_415AEB00* AllocatorInstance() { return (IAllocator_415AEB00*)dbg_1436E8960::bc::AllocatorInstance(); }
}

static __forceinline void* sub_00000001406399A0(void* pArg1, void* pArg2, unsigned long long nArg3, unsigned char nArg4)
{
    BC_ASSERT_TEXT(nArg3 <= 16, "align <= BC_DEFAULT_ALLOC_ALIGNMENT");
    void* pLocal2;
    if (nArg4 && pArg2 <= (void*)40 && nArg3 <= 8)
    {
        pLocal2 = pArg1;
    }
    else
    {
        void* pLocal3 = bc::AllocatorInstance();
        pLocal2 = ((Interface_1414CB5E0*)pLocal3)->vf1(pArg2, 16);
    }
    void* pLocal1 = pLocal2;
    if (pLocal1 != pArg1)
    {
        sub_000000014063A240(pArg1, pLocal1);
    }
    return pLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140639CF0 {
struct Object_1414CBC40;
struct Object_1414CBC40
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_0000000140639CF0(Object_1414CBC40* pArg1)
{
    pArg1->n08 = 0;
}

}
namespace dbg_140639F50 {
struct UNIT;

static __forceinline UNIT* sub_0000000140639ED0(UNIT* a0) { return (UNIT*)dbg_140639ED0::sub_0000000140639ED0((void*)a0); }

static __forceinline UNIT* sub_0000000140639F50(UNIT* pUnit)
{
    return sub_0000000140639ED0(pUnit);
}

}
namespace dbg_14063A1B0 {
static __forceinline void* sub_000000014063A1B0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140638240 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14034DD50;
struct Object_14034DD50_1;
struct Object_14034DD50_2;
struct Object_14034DD50_3;
struct Object_14034DD50_3
{
    void* _unk0x00[2];
};
struct Object_14034DD50_2
{
    void* _unk0x00[1];
};
struct Object_14034DD50_1
{
    void* _unk0x00[3];
};
struct Object_14034DD50
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    unsigned char n10;                      // 0x10
    char _unk0x11[0x7];
};

static __forceinline void* sub_0000000140638740(void* a0) { return (void*)dbg_140638740::sub_0000000140638740((void*)a0); }
static __forceinline void* sub_00000001406381E0(void* a0, void* a1) { dbg_1406381E0::sub_00000001406381E0((void*)a0, (void*)a1); return (void*)0; }
static __forceinline void* sub_0000000140638540(void* a0) { return (void*)dbg_140638540::sub_0000000140638540((void*)a0); }
static __forceinline void* sub_0000000140638760(void* a0, void* a1) { return (void*)dbg_140638760::sub_0000000140638760((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140638A90(void* a0, void* a1) { return (void*)dbg_140638A90::sub_0000000140638A90((dbg_140638A90::D2Record140B65730Strc*)a0, (void*)a1); }
static __forceinline void sub_0000000140639020(void* a0) { dbg_140639020::sub_0000000140639020((dbg_140639020::Object_140356580*)a0); }
static __forceinline void* sub_00000001406399A0(void* a0, void* a1, void* a2, unsigned char a3) { return (void*)dbg_1406399A0::sub_00000001406399A0((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2, (unsigned char)a3); }
static __forceinline void sub_0000000140639CF0(void* a0) { dbg_140639CF0::sub_0000000140639CF0((dbg_140639CF0::Object_1414CBC40*)a0); }
static __forceinline void* sub_0000000140639F50(void* a0) { return (void*)dbg_140639F50::sub_0000000140639F50((dbg_140639F50::UNIT*)a0); }
static __forceinline void* sub_000000014063A1B0(void* a0) { return (void*)dbg_14063A1B0::sub_000000014063A1B0((void*)a0); }

static __forceinline void* sub_0000000140638240(void* pArg1, void* pArg2)
{
    BC_ASSERT_TEXT(!sub_0000000140639F50(pArg1), "Impl() == nullptr");
    Object_14034DD50 tLocal1;
    Object_14034DD50_1 tLocal2;
    tLocal1 = *(Object_14034DD50*)sub_0000000140638540(&tLocal2);
    void* pLocal3 = sub_00000001406399A0(pArg1, tLocal1.p00, tLocal1.p08, tLocal1.n10);
    Object_14034DD50_2 tLocal4;
    Object_14034DD50_3 tLocal5;
    sub_0000000140638760(&tLocal5, sub_0000000140638A90(&tLocal4, pArg1));
    sub_00000001406381E0(pLocal3, sub_0000000140638740(pArg2));
    sub_0000000140639CF0(&tLocal5);
    void* pLocal6 = sub_000000014063A1B0(pArg1);
    sub_0000000140639020(&tLocal5);
    return pLocal6;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140639CB0 {
struct Object_1414CBC00;
struct Object_1414CBC00
{
    virtual void Slot0(int);
};

static __forceinline void sub_0000000140639CB0(Object_1414CBC00* pArg1)
{
    pArg1->Slot0(0);
}

}
namespace dbg_140639B80 {
struct Object_1414CBC00;

static __forceinline void sub_0000000140639CB0(Object_1414CBC00* a0) { dbg_140639CB0::sub_0000000140639CB0((dbg_140639CB0::Object_1414CBC00*)a0); }
static __forceinline void sub_0000000140639DB0(void* a0) { dbg_140639DB0::sub_0000000140639DB0((void*)a0); }
static __forceinline void* sub_0000000140639F50(void* a0) { return (void*)dbg_140639F50::sub_0000000140639F50((dbg_140639F50::UNIT*)a0); }

static __forceinline void sub_0000000140639B80(void* pArg1)
{
    void* pLocal1 = sub_0000000140639F50(pArg1);
    if (pLocal1)
    {
        sub_0000000140639CB0((Object_1414CBC00*)pLocal1);
        sub_0000000140639DB0(pArg1);
    }
}

}
namespace dbg_140638190 {
static __forceinline void sub_0000000140638240(void* a0, void* a1) { dbg_140638240::sub_0000000140638240((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140638740(void* a0) { return (void*)dbg_140638740::sub_0000000140638740((void*)a0); }
static __forceinline void sub_0000000140639B80(void* a0) { dbg_140639B80::sub_0000000140639B80((void*)a0); }

static __forceinline void sub_0000000140638190(void* pArg1, void* pArg2)
{
    sub_0000000140639B80(pArg1);
    sub_0000000140638240(pArg1, sub_0000000140638740(pArg2));
}

}
namespace dbg_140638A20 {
static __forceinline void* sub_0000000140638A20(void* pValue)
{
    return pValue;
}

}
namespace dbg_140638C50 {
struct TaggedPointer_1403394C0
{
    unsigned long long aValue[1];           // 0x00

    TaggedPointer_1403394C0();
    __forceinline void Set(void* a0) { dbg_14063A240::sub_000000014063A240((long long*)this, (long long)(unsigned long long)a0); }
};

__forceinline TaggedPointer_1403394C0::TaggedPointer_1403394C0()
{
    Set(nullptr);
}

}
namespace dbg_140638CF0 {
static __forceinline void sub_0000000140638C50(void* a0) { new (Rel_Place(), (void*)a0) dbg_140638C50::TaggedPointer_1403394C0(); }

static __forceinline void* sub_0000000140638CF0(void* pThis)
{
    sub_0000000140638C50(pThis);
    return pThis;
}

}
namespace dbg_1406380D0 {
struct Object_1404C5370;
struct Object_1404C5370
{
    unsigned char n00;                  // 0x00
};

static __forceinline bool sub_0000000140631CB0(void* a0) { return dbg_140631CB0::sub_0000000140631CB0((void*)a0); }
static __forceinline void sub_0000000140638190(void* a0, void* a1) { dbg_140638190::sub_0000000140638190((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140638A20(void* a0) { return (void*)dbg_140638A20::sub_0000000140638A20((void*)a0); }
static __forceinline void sub_0000000140638CF0(void* a0) { dbg_140638CF0::sub_0000000140638CF0((void*)a0); }

static __forceinline void* sub_00000001406380D0(Object_1404C5370* pArg1, void* pArg2)
{
    sub_0000000140638CF0(&pArg1->n00);
    if (!sub_0000000140631CB0(&pArg2))
    {
        sub_0000000140638190(&pArg1->n00, sub_0000000140638A20(&pArg2));
    }
    return pArg1;
}

}
namespace dbg_140638AC0 {
static __forceinline void* sub_0000000140638AC0(void** pArg1, void** pArg2)
{
    *pArg1 = *pArg2;
    return pArg1;
}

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
struct Object_14061C070;
struct UNIT;
struct Object_1406317F0;
struct Object_1406317F0_1;
struct Object_1406317F0
{
    char _unk0x00[0x8];
    int n08;                            // 0x08
    char _unk0x0C[0x4];
};
struct Object_1406317F0_1
{
    void* _unk0x00[6];
};

extern Object_14061C070 g_00000001418F7820[];   // 0x00000001418F7820
struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
static __forceinline void sub_00000001406315F0(void* a0, float a1) { dbg_1406315F0::sub_00000001406315F0((dbg_1406315F0::UNIT*)a0, a1); }
static __forceinline void* sub_00000001406380D0(void* a0, void* a1) { return (void*)dbg_1406380D0::sub_00000001406380D0((dbg_1406380D0::Object_1404C5370*)a0, (void*)a1); }
static __forceinline void sub_0000000140638AC0(void* a0, void* a1) { dbg_140638AC0::sub_0000000140638AC0((void**)a0, (void**)a1); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
bool sub_0000000140290D20(UNIT*, int, void*, void*);   // 0x0000000140290D20
// iblis: differs the debug build's source gives it this prototype

// 0x000000014010E730
void sub_000000014010E730(void* pArg1, float fArg2)
{
    void* pLocal1 = Call_sub_0000000140067500((UNIT*)pArg1);
    void* pLocal2;
    sub_0000000140638AC0(&pLocal2, &pLocal1);
    int nLocal3 = UnitGetMode((UNIT const*)pArg1);
    int nLocal4 = ((Object_1406317F0*)g_00000001418F7820)[nLocal3].n08;
    void* pLocal5 = pLocal1;
    Object_1406317F0_1 tLocal7;
    void* pLocal6 = &tLocal7;
    void* pLocal8 = sub_00000001406380D0(pLocal6, pLocal2);
    sub_0000000140290D20((UNIT*)pArg1, nLocal4, pLocal8, pLocal5);
    sub_00000001406315F0(pArg1, fArg2);
}

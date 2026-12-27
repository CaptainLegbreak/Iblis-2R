// The Debug build's source for this function (Iblis-2R-Debug 0x1404B0730) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_140421D10 {
extern bool g_0000000141C79046;   // 0x0000000141C79046

static __forceinline int sub_0000000140421D10()
{
    return g_0000000141C79046;
}

}
namespace dbg_140388900 {
#define BC_ASSERT(...) ((void)0)
struct sub_0000000140388900_Object;

struct sub_0000000140388900_UniquePtr
{
    sub_0000000140388900_Object* m_pointer;                   // +0x00

    sub_0000000140388900_Object* operator->() const;
};

__forceinline sub_0000000140388900_Object* sub_0000000140388900_UniquePtr::operator->() const
{
    BC_ASSERT(m_pointer);
    return m_pointer;
}
#undef BC_ASSERT
}
namespace dbg_1403690F0 {
struct D2TerrorZoneTableStrc
{
    char _unk0x00[0x14];
    int n14;                                         // +0x14
};

template <typename T>
struct TerrorZoneUniquePtr
{
    T* m_pointer;

    __forceinline T* operator->() const { return (T*)((dbg_140388900::sub_0000000140388900_UniquePtr*)this)->operator->(); }
};

struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline int GameGetFrameCount()
{
    return (*(TerrorZoneUniquePtr<D2TerrorZoneTableStrc>*)&g_0000000141D22448)->n14;
}

}
namespace dbg_1404B35C0 {
static __forceinline int sub_00000001404B35C0(void* pArg1, int nArg2)
{
    int nLocal1 = nArg2 & 0xF;
    int nLocal2 = 0;
    switch (nLocal1)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        nLocal2 = 398;
        break;
    case 10:
    case 11:
        nLocal2 = 401;
    }
    return nLocal2;
}

}
namespace dbg_1404B3860 {
struct Object_1404B3860;
struct Object_1404B3860
{
    char _unk0x00[0xC8];
    int nC8;                                // 0xC8
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void sub_00000001404B3860(void* pArg1, int nArg2)
{
    Object_1404B3860* pLocal1 = (Object_1404B3860*)pArg1;
    pLocal1 || (_wassert(L"ptUnit", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\UnitSnd.cpp", 0xDBE), 0);
    pLocal1->nC8 = nArg2;
}
#undef _wassert
}
namespace dbg_1409F5EE0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x110];
    int dwNodeIndex;                        // 0x110
};

static __forceinline int UnitGetNodeIndex(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return hUnit->dwNodeIndex;
}
#undef BC_ASSERT
}
namespace dbg_1404B43E0 {
struct UNIT;

extern int g_0000000141C7D280;   // 0x0000000141C7D280
static __forceinline int GameGetFrameCount() { return dbg_1403690F0::GameGetFrameCount(); }
static __forceinline int sub_00000001404B35C0(void* a0, int a1) { return dbg_1404B35C0::sub_00000001404B35C0((void*)a0, a1); }
static __forceinline void sub_00000001404B3860(void* a0, int a1) { dbg_1404B3860::sub_00000001404B3860((void*)a0, a1); }
void* SOUNDINST_PlaySound(int, UNIT*, int, int, unsigned char);   // 0x00000001400F0180
// iblis: differs the debug build's source gives it this prototype
static __forceinline int UnitGetNodeIndex(UNIT* a0) { return dbg_1409F5EE0::UnitGetNodeIndex((dbg_1409F5EE0::UNIT*)a0); }

static __forceinline void UNITSND_PlayHitClassSound(void* pArg1)
{
    int nLocal1 = UnitGetNodeIndex((UNIT*)pArg1);
    int nLocal2 = sub_00000001404B35C0(pArg1, nLocal1);
    SOUNDINST_PlaySound(nLocal2, (UNIT*)pArg1, 0, 0, 0);
    sub_00000001404B3860(pArg1, GameGetFrameCount());
    g_0000000141C7D280 = GameGetFrameCount();
}

}
struct UNIT;
struct Object_1404B0730;
struct Object_1404B0730_1;
struct Object_1404B0730_2;
struct Object_1404B0730_1
{
    char _unk0x00[0x4];
    unsigned char n04;                  // 0x04
    unsigned char n05;                  // 0x05
    char _unk0x06[0x2];
};
struct Object_1404B0730_2
{
    int n00;                            // 0x00
    char _unk0x04[0x4];
};
struct Object_1404B0730
{
    char _unk0x00[0x78];
    Object_1404B0730_1 a78[1];
    Object_1404B0730_2 a80[1];
};

static __forceinline unsigned char sub_0000000140421D10() { return (unsigned char)dbg_140421D10::sub_0000000140421D10(); }
struct Unit;
void sub_000000014011D800(Unit*, int, int);   // 0x000000014011D800
static __forceinline void Call_sub_000000014011D800(UNIT* a0, int a1, int a2) { sub_000000014011D800((Unit*)a0, a1, a2); }
struct D2UnitStrc;
int sub_000000014011B9D0(D2UnitStrc*);   // 0x000000014011B9D0
static __forceinline int Call_sub_000000014011B9D0(void* a0) { return (int)sub_000000014011B9D0((D2UnitStrc*)a0); }
struct Record_14011BA40;
int sub_000000014011BA40(Record_14011BA40*);   // 0x000000014011BA40
static __forceinline int Call_sub_000000014011BA40(void* a0) { return (int)sub_000000014011BA40((Record_14011BA40*)a0); }
struct D2UnitStrc;
int sub_000000014011BAA0(D2UnitStrc*);   // 0x000000014011BAA0
static __forceinline int Call_sub_000000014011BAA0(void* a0) { return (int)sub_000000014011BAA0((D2UnitStrc*)a0); }
struct Record_14011CF50;
struct Unit_000000014010F610;
Record_14011CF50* sub_000000014011BB00(Unit_000000014010F610*);   // 0x000000014011BB00
static __forceinline void* Call_sub_000000014011BB00(void* a0) { return (void*)sub_000000014011BB00((Unit_000000014010F610*)a0); }
struct Unit_000000014010F610;
void sub_000000014011D040(Unit_000000014010F610*);   // 0x000000014011D040
static __forceinline void Call_sub_000000014011D040(UNIT* a0) { sub_000000014011D040((Unit_000000014010F610*)a0); }
struct D2UnitStrc;
void UNITSND_PlayHitSound(D2UnitStrc*, int);   // 0x000000014011DAA0
static __forceinline void Call_UNITSND_PlayHitSound(UNIT* a0, int a1) { UNITSND_PlayHitSound((D2UnitStrc*)a0, a1); }
static __forceinline void UNITSND_PlayHitClassSound(void* a0) { dbg_1404B43E0::UNITSND_PlayHitClassSound((void*)a0); }
struct Unit_14011DDF0;
void sub_000000014011DDF0(Unit_14011DDF0*, int);   // 0x000000014011DDF0
static __forceinline void Call_sub_000000014011DDF0(void* a0, int a1) { sub_000000014011DDF0((Unit_14011DDF0*)a0, a1); }
void* SOUNDINST_PlaySound(int, UNIT*, int, int, unsigned char);   // 0x00000001400F0180
// iblis: differs the debug build's source gives it this prototype

// 0x000000014011DF10
void UNITSND_UpdateUnitSound(void* pArg1, int nArg2, int nArg3)
{
    int nLocal1 = Call_sub_000000014011BA40(pArg1);
    int nLocal2 = Call_sub_000000014011B9D0(pArg1);
    int nLocal3 = nArg3 ? nArg2 : Call_sub_000000014011BAA0(pArg1);
    if (!nLocal1)
    {
        switch ((unsigned int)nLocal3)
        {
        case 7:
        case 8:
            if (!sub_0000000140421D10())
            {
                Call_sub_000000014011D800((UNIT*)pArg1, nLocal3, 1);
            }
            break;
        case 15:
            if (nLocal2 == 4)
            {
                Call_sub_000000014011D800((UNIT*)pArg1, nLocal3, 1);
            }
            break;
        case 16:
            if (nLocal2 == 6)
            {
                Call_sub_000000014011D800((UNIT*)pArg1, nLocal3, 1);
            }
            break;
        case 0:
        case 4:
        case 19:
            Call_UNITSND_PlayHitSound((UNIT*)pArg1, nLocal3);
            break;
        case 9:
            UNITSND_PlayHitClassSound(pArg1);
            break;
        case 12:
            if (nLocal2 == 6)
            {
                SOUNDINST_PlaySound(255, (UNIT*)pArg1, 4, 0, 0);
                break;
            }
            SOUNDINST_PlaySound(255, (UNIT*)pArg1, 0, 0, 0);
        }
    }
    if (nLocal1 == 1)
    {
        Object_1404B0730* pLocal4 = (Object_1404B0730*)Call_sub_000000014011BB00(pArg1);
        if (!pLocal4)
        {
            return;
        }
        int nLocal5 = 0;
        for (; nLocal5 < 3; ++nLocal5)
        {
            if (nLocal3 != pLocal4->a78[nLocal5].n04)
            {
                continue;
            }
            if (pLocal4->a80[nLocal5].n00 < 0)
            {
                nLocal3 = pLocal4->a78[nLocal5].n05;
            }
        }
        switch ((unsigned int)nLocal3)
        {
        case 4:
        case 5:
            if (!sub_0000000140421D10())
            {
                Call_sub_000000014011D800((UNIT*)pArg1, nLocal3, 1);
            }
            break;
        case 0:
        case 3:
        case 13:
            Call_UNITSND_PlayHitSound((UNIT*)pArg1, nLocal3);
            return;
        case 8:
        case 9:
        case 10:
        case 11:
            Call_sub_000000014011DDF0(pArg1, nLocal3);
            return;
        case 12:
            Call_sub_000000014011D040((UNIT*)pArg1);
        }
    }
}

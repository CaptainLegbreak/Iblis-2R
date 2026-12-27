// The Debug build's source for this function (Iblis-2R-Debug 0x140C1A890) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3EF0 {
#define D2_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef D2_ASSERT
}
namespace dbg_140C9B810 {
#define D2_ASSERT_TEXT(expr, text) ((void)0)
#define D2_ASSERT(...) ((void)0)
struct Object_140C9B810;
struct Object_140C9B810
{
    char _unk0x00[0x148];
    void* p148;                         // 0x148
};

static __forceinline void* UnitGetEventList(void* hUnit)
{
    D2_ASSERT_TEXT(hUnit, "hUnit");
    if (!hUnit)
    {
        return 0;
    }
    Object_140C9B810* pLocal1 = (Object_140C9B810*)hUnit;
    return pLocal1->p148;
}
#undef D2_ASSERT_TEXT
#undef D2_ASSERT
}
namespace dbg_140C94A50 {
#define D2_ASSERT_TEXT(expr, text) ((void)0)
#define D2_ASSERT(...) ((void)0)
struct D2EventTimerStrc;
struct D2GameStrc;
struct UNIT;
struct D2EventTimerStrc
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    UNIT* pUnit;                            // 0x08
    char _unk0x10[0x8];
    int an18[1];                            // 0x18
    char _unk0x1C[0x1C];
    D2EventTimerStrc* pNext;                // 0x38
};

struct Game;
struct UnitEvent;
void sub_00000001402EB5B0(Game*, UnitEvent*);   // 0x00000001402EB5B0
static __forceinline void Call_sub_00000001402EB5B0(D2GameStrc* a0, D2EventTimerStrc* a1) { sub_00000001402EB5B0((Game*)a0, (UnitEvent*)a1); }
static __forceinline void* UnitGetEventList(void* a0) { return (void*)dbg_140C9B810::UnitGetEventList((void*)a0); }

static __forceinline void EVENT_DeleteEvent(D2GameStrc* pArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    D2_ASSERT_TEXT(nArg3 != 14, "eEventType != EVENT_CALLBACK");
    D2EventTimerStrc* pLocal1 = (D2EventTimerStrc*)UnitGetEventList(pArg2);
    while (pLocal1)
    {
        D2EventTimerStrc* pLocal2 = pLocal1->pNext;
        D2_ASSERT_TEXT(pLocal1->pUnit == pArg2, "ptEvent->hUnit == hUnit");
        if (pLocal1->n00 == nArg3 && (nArg4 == 0 || pLocal1->an18[0] == nArg4))
            Call_sub_00000001402EB5B0(pArg1, pLocal1);
        pLocal1 = pLocal2;
    }
}
#undef D2_ASSERT_TEXT
#undef D2_ASSERT
}
struct D2GameStrc;
struct Object_140C9B2D0;
struct UNIT;
struct Object_140C1A890;
struct Object_140C1A890
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
    char _unk0x10[0x10];
    unsigned char n20;                  // 0x20
};

static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
void MONSTERMODE_CleanupDeath(void*, void*, unsigned char);   // 0x0000000140387EA0
static __forceinline void EVENT_DeleteEvent(D2GameStrc* a0, UNIT* a1, int a2, int a3) { dbg_140C94A50::EVENT_DeleteEvent((dbg_140C94A50::D2GameStrc*)a0, (dbg_140C94A50::UNIT*)a1, a2, a3); }
int sub_000000014032D230(Object_140C9B2D0*, void*, int);   // 0x000000014032D230
// iblis: differs the debug build's source gives it this prototype

// 0x000000014038AEA0
int MONSTERMODE_StartDead(void* pArg1, Object_140C1A890* pArg2)
{
    void* pLocal1 = pArg2->p08;
    if (UnitGetMode((UNIT const*)pLocal1))
    {
        MONSTERMODE_CleanupDeath(pArg1, pLocal1, pArg2->n20);
    }
    sub_000000014032D230((Object_140C9B2D0*)pArg1, pLocal1, 12);
    EVENT_DeleteEvent((D2GameStrc*)pArg1, (UNIT*)pLocal1, 8, 0);
    EVENT_DeleteEvent((D2GameStrc*)pArg1, (UNIT*)pLocal1, 9, 0);
    return 1;
}

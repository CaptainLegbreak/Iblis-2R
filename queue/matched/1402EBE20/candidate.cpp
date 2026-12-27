// The Debug build's source for this function (Iblis-2R-Debug 0x140C96130) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_140E81050 {
static __forceinline void ITEMMODE_UpdateItemStatListExpiration(void* pArg1, void* pArg2, int nArg3)
{
    void* pLocal1 = (void*)((long long*)((void*)""))[nArg3];
    ((void (*)(void*, void*))pLocal1)(pArg1, pArg2);
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
typedef void (*Fn_140C96130)(void*, void*, bool, int, int);
struct D2EventTimerStrc;
struct D2GameStrc;
struct Object_140C96130;
struct Object_140C96130
{
    char _unk0x00[0x1430];
    D2EventTimerStrc* p1430;                // 0x1430
};
struct D2EventTimerStrc
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x1];
    unsigned short nFlags;                  // 0x02
    int nUnitType;                          // 0x04
    void* pUnit;                            // 0x08
    char _unk0x10[0x8];
    int an18[1];                            // 0x18
    char _unk0x1C[0xC];
    D2EventTimerStrc* pNextFreeEventTimer;  // 0x28
    char _unk0x30[0x18];
    Fn_140C96130 p48;                       // 0x48
};
struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

struct Game;
struct UnitEvent;
void sub_00000001402EB5B0(Game*, UnitEvent*);   // 0x00000001402EB5B0
static __forceinline void Call_sub_00000001402EB5B0(D2GameStrc* a0, D2EventTimerStrc* a1) { sub_00000001402EB5B0((Game*)a0, (UnitEvent*)a1); }
static __forceinline void sub_0000000140E81050(void* a0, void* a1, int a2) { dbg_140E81050::ITEMMODE_UpdateItemStatListExpiration((void*)a0, (void*)a1, a2); }

// 0x00000001402EBE20
void sub_00000001402EBE20(D2GameStrc* pArg1, Object_140C96130* pArg2, D2EventTimerStrc* pArg3, int nArg4)
{
    pArg2->p1430 = nullptr;
    if (nArg4 != 0)
    {
        while (pArg3)
        {
            pArg2->p1430 = pArg3->pNextFreeEventTimer;
            if (pArg3->nUnitType == pArg1->dwGameFrame)
            {
                pArg3->nFlags |= 1;
                BC_ASSERT_TEXT(!(pArg3->nFlags & 2), "!(ptEvent->wFlags & EVENT_UNREGISTERED_FLAG)");
                if (pArg3->p48)
                    pArg3->p48(pArg1, pArg3->pUnit, *(bool*)&pArg3->n00, pArg3->an18[0], pArg3->an18[1]);
                else
                    sub_0000000140E81050(pArg1, pArg3->pUnit, pArg3->n00);
                pArg3->nFlags &= -2;
                Call_sub_00000001402EB5B0(pArg1, pArg3);
            }
            pArg3 = pArg2->p1430;
        }
        return;
    }
    while (pArg3)
    {
        pArg2->p1430 = pArg3->pNextFreeEventTimer;
        pArg3->nFlags |= 1;
        BC_ASSERT_TEXT(!(pArg3->nFlags & 2), "!(ptEvent->wFlags & EVENT_UNREGISTERED_FLAG)");
        if (pArg3->p48)
            pArg3->p48(pArg1, pArg3->pUnit, *(bool*)&pArg3->n00, pArg3->an18[0], pArg3->an18[1]);
        else
            sub_0000000140E81050(pArg1, pArg3->pUnit, pArg3->n00);
        pArg3->nFlags &= -2;
        if (pArg3->nFlags & 8)
            Call_sub_00000001402EB5B0(pArg1, pArg3);
        pArg3 = pArg2->p1430;
    }
}

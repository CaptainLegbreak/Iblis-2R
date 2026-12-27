// Runs a list of unit events: each calls its own callback or the default one of its kind, then is freed when it is due
// (when a frame was asked for) or was marked for it.
// iblis: std:c++17
typedef void (*Fn_1402EBBC0)(void*, void*, bool, int, int);
struct D2EventTimerStrc;
struct D2GameStrc;
struct Object_1402EBBC0;
struct Object_1402EBBC0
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
    Fn_1402EBBC0 p48;                       // 0x48
};
struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

typedef void (*DefaultFn_1402EBBC0)(D2GameStrc*, void*);
extern DefaultFn_1402EBBC0 g_0000000141646480[];   // 0x0000000141646480

struct Game;
struct UnitEvent;
void sub_00000001402EB5B0(Game*, UnitEvent*);   // 0x00000001402EB5B0
static __forceinline void Call_sub_00000001402EB5B0(D2GameStrc* a0, D2EventTimerStrc* a1) { sub_00000001402EB5B0((Game*)a0, (UnitEvent*)a1); }

// 0x00000001402EBBC0
void sub_00000001402EBBC0(D2GameStrc* pArg1, Object_1402EBBC0* pArg2, D2EventTimerStrc* pArg3, int nArg4)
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
                if (pArg3->p48)
                    pArg3->p48(pArg1, pArg3->pUnit, *(bool*)&pArg3->n00, pArg3->an18[0], pArg3->an18[1]);
                else
                    g_0000000141646480[pArg3->n00](pArg1, pArg3->pUnit);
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
        if (pArg3->p48)
            pArg3->p48(pArg1, pArg3->pUnit, *(bool*)&pArg3->n00, pArg3->an18[0], pArg3->an18[1]);
        else
            g_0000000141646480[pArg3->n00](pArg1, pArg3->pUnit);
        pArg3->nFlags &= -2;
        if (pArg3->nFlags & 8)
            Call_sub_00000001402EB5B0(pArg1, pArg3);
        pArg3 = pArg2->p1430;
    }
}

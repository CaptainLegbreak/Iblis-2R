struct D2UnitStrc;
struct D2GameStrc
{
    char pad000[0x170];
    int nFrame;                             // 0x170
};
struct UnitEvent
{
    typedef void (*Fn)(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char type, int nSkillId, int nArg2);
    unsigned char type;                     // 0x00
    unsigned short wFlags;                  // 0x02
    int nFrame;                             // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    char pad10[8];
    int nSkillId;                           // 0x18
    int nArg2;                              // 0x1C
    int nArg3;                              // 0x20
    UnitEvent* pListNext;                   // 0x28
    char pad30[0x18];
    Fn pfnEvent;                            // 0x48
};
struct EventQueue_1402EBD00
{
    char pad0000[0x1430];
    UnitEvent* pNext;                       // 0x1430
};
typedef void (*TypeFn_1402EB8F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nArg2, int nArg3);
extern const TypeFn_1402EB8F0 g_0000000141645F60[15];   // 0x0000000141645F60
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0

inline void Run_1402EB8F0(D2GameStrc* pGame, UnitEvent* pEvent)
{
    pEvent->wFlags |= 1;
    if (pEvent->pfnEvent)
        pEvent->pfnEvent(pGame, pEvent->pUnit, pEvent->type, pEvent->nSkillId, pEvent->nArg2);
    else if (pEvent->type < 15)
    {
        const TypeFn_1402EB8F0 pfnType = g_0000000141645F60[pEvent->type];
        if (pfnType)
            pfnType(pGame, pEvent->pUnit, pEvent->nSkillId, pEvent->nArg2, pEvent->nArg3);
    } 
    pEvent->wFlags &= ~1;
}

// Runs a list of unit events through their own function or the one of their type: those due in this frame, each
// freed after it, or all of them, freeing the marked ones.
// 0x00000001402EB8F0
void sub_00000001402EB8F0(D2GameStrc* pGame, EventQueue_1402EBD00* pQueue, UnitEvent* pEvent, int bDueOnly)
{
    pQueue->pNext = nullptr;
    if (!pEvent)
        return;
    if (bDueOnly)
    {
        do
        {
            pQueue->pNext = pEvent->pListNext;
            if (pEvent->nFrame == pGame->nFrame)
            {
                Run_1402EB8F0(pGame, pEvent);
                sub_00000001402EB5B0(pGame, pEvent);
            }
            pEvent = pQueue->pNext;
        } while (pEvent);
    }
    else
    {
        do
        {
            pQueue->pNext = pEvent->pListNext;
            Run_1402EB8F0(pGame, pEvent);
            if (pEvent->wFlags & 8)
                sub_00000001402EB5B0(pGame, pEvent);
            pEvent = pQueue->pNext;
        } while (pEvent);
    }
}

struct Room_1402EB5B0;
struct D2GameStrc;
struct UnitEvent
{
    unsigned char type;                    // 0x00
    unsigned short wFlags;                  // 0x02
    int nUnitId;                            // 0x04
    void* pUnit;                            // 0x08
    char pad10[8];
    int nSkillId;                             // 0x18
    int nSecond;                            // 0x1C
    int nThird;                             // 0x20
    UnitEvent* pListNext;                   // 0x28
    char pad30[0x18];
    void (*pfnCallback)(D2GameStrc* pGame, void* pUnit, unsigned char type, int nSkillId, int nSecond);   // 0x48
};
struct UnitLists_1402EBA70
{
    char pad0000[0x1430];
    UnitEvent* pIterator;                   // 0x1430
};
struct D2GameStrc
{
    char pad000[0x170];
    int nFrame;                             // 0x170
};
void sub_000000014038CDA0(D2GameStrc* pGame, void* pUnit, int type, int nSkillId, int nSecond, int nThird);   // 0x000000014038CDA0
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0

inline void Fire_1402EBA70(D2GameStrc* pGame, UnitEvent* pEvent)
{
    pEvent->wFlags |= 1;
    if (pEvent->pfnCallback)
        pEvent->pfnCallback(pGame, pEvent->pUnit, pEvent->type, pEvent->nSkillId, pEvent->nSecond);
    else
        sub_000000014038CDA0(pGame, pEvent->pUnit, pEvent->type, pEvent->nSkillId, pEvent->nSecond, pEvent->nThird);
    pEvent->wFlags &= ~1;
}

// Runs the events of a list: those that are due now and go away after it, or all of them.
// 0x00000001402EBA70
void sub_00000001402EBA70(D2GameStrc* pGame, UnitLists_1402EBA70* pLists, UnitEvent* pEvent, int bTimed)
{
    pLists->pIterator = nullptr;
    if (bTimed)
    {
        while (pEvent)
        {
            pLists->pIterator = pEvent->pListNext;
            if (pEvent->nUnitId == pGame->nFrame)
            {
                Fire_1402EBA70(pGame, pEvent);
                sub_00000001402EB5B0(pGame, pEvent);
            }
            pEvent = pLists->pIterator;
        }
    }
    else
    {
        while (pEvent)
        {
            pLists->pIterator = pEvent->pListNext;
            Fire_1402EBA70(pGame, pEvent);
            if (pEvent->wFlags & 8)
                sub_00000001402EB5B0(pGame, pEvent);
            pEvent = pLists->pIterator;
        }
    }
}

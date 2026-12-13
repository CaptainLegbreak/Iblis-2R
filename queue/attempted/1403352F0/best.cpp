struct Game;
struct UnitEvent
{
    char _unk0x00[0x8];
    void* pOwner;
    char _unk0x10[0x28];
    UnitEvent* pNext;
};
void sub_0000000140335020(Game*, UnitEvent*);   // 0x0000000140335020
struct Holder1403352F0
{
    char _unk0x00[0x148];
    UnitEvent* pEvents;
};

// Removes every event the unit holds.
// 0x00000001403352F0
void sub_00000001403352F0(Game* pGame, Holder1403352F0* pHolder)
{
    if (pHolder)
    {
        for (UnitEvent* pEvent = pHolder->pEvents; pEvent;)
        {
            UnitEvent* pNext = pEvent->pNext;
            sub_0000000140335020(pGame, pEvent);
            pEvent->pOwner = 0;
            pEvent = pNext;
        }
        pHolder->pEvents = 0;
    }
}

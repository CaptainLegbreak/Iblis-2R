struct IAllocator_14038CCE0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* pMem);
};

struct Timer_14038CCE0
{
    unsigned int dw00;                      // 0x00
    unsigned int dwFrame;                   // 0x04
};

struct D2GameStrc
{
    char pad000[0x170];
    unsigned int frame;                     // 0x170
};

struct D2UnitStrc
{
    char pad000[0xF8];
    Timer_14038CCE0* pTimer;                // 0xF8
    char pad100[0x124 - 0x100];
    unsigned int dwFlagEx;                  // 0x124
};

struct Game;
struct Unit;

void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void Event(Game* pGame, Unit* pUnit, int nEvent, unsigned int dwFrame, void* pArg5, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

// 0x000000014038CCE0
void sub_000000014038CCE0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;

    Timer_14038CCE0* pTimer = pUnit->pTimer;
    if (!pTimer)
        return;

    unsigned int dwFrame = pTimer->dwFrame;
    if (dwFrame <= pGame->frame)
    {
        sub_000000014075F1C0();
        reinterpret_cast<IAllocator_14038CCE0*>((char*)&allocator)->Free(pTimer);
        pUnit->pTimer = nullptr;
        sub_0000000140262540(pUnit);
        pUnit->dwFlagEx |= 0x100;
    }
    else
    {
        Event(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 6, dwFrame, nullptr, 0, 0, 0);
    }
}

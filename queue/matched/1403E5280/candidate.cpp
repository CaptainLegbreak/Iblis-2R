struct IAllocator_1403E5280
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* pMem);
};

struct Timer_1403E5280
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
    Timer_1403E5280* pTimer;                // 0xF8
    char pad100[0x124 - 0x100];
    unsigned int dwFlagEx;                  // 0x124
};

struct Game;
struct Unit;

void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_0000000140336310(Game* pGame, Unit* pUnit, int nEvent, unsigned int dwFrame, void* pArg5, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

// 0x00000001403E5280
void sub_00000001403E5280(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;

    Timer_1403E5280* pTimer = pUnit->pTimer;
    if (!pTimer)
        return;

    unsigned int dwFrame = pTimer->dwFrame;
    if (dwFrame <= pGame->frame)
    {
        sub_00000001407D0100();
        reinterpret_cast<IAllocator_1403E5280*>(g_0000000141D0B100)->Free(pTimer);
        pUnit->pTimer = nullptr;
        sub_00000001402AA2B0(pUnit);
        pUnit->dwFlagEx |= 0x100;
    }
    else
    {
        sub_0000000140336310(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 6, dwFrame, nullptr, 0, 0, 0);
    }
}

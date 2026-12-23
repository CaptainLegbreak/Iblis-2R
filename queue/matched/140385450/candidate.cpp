struct Timer_140385450
{
    int n00;                                // 0x00
    unsigned int nFrame;                    // 0x04
};

struct D2UnitStrc
{
    char _unk0x00[0xF8];
    Timer_140385450* pTimer;                // 0xF8
    char _unk0x100[0x24];
    unsigned int dwFlagEx;                  // 0x124
};

struct D2GameStrc
{
    char _unk0x00[0x170];
    int frame;                              // 0x170
};

struct Allocator_140385450
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // 0x20
};

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void sub_0000000140336310(D2GameStrc*, D2UnitStrc*, int, unsigned int, void*, int, int, int);   // 0x0000000140336310
// iblis: differs the game and unit are D2GameStrc/D2UnitStrc here (Game*/Unit* in the declaring units)

// 0x0000000140385450
void sub_0000000140385450(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;

    Timer_140385450* pTimer = pUnit->pTimer;
    if (!pTimer)
        return;

    if (pTimer->nFrame <= pGame->frame)
    {
        sub_00000001407D0100();
        reinterpret_cast<Allocator_140385450*>((char*)&allocator)->Free(pTimer);
        pUnit->pTimer = nullptr;
        sub_00000001402AA2B0(pUnit);
        pUnit->dwFlagEx |= 0x100;
    }
    else
    {
        sub_0000000140336310(pGame, pUnit, 6, pTimer->nFrame, nullptr, 0, 0, 0);
    }
}

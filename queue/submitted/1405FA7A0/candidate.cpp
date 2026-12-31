struct UI
{
    char pad00[0xB9];
    bool bEnabled;                       // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Widget_1405FA7A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool HandleInput(void* pInput);
    char pad08[0x128];
    void* pFirst;                       // 0x130
    void* pSecond;                      // 0x138
};

// A slot index, or -1 for none.
struct Slot_1405FA7A0
{
    int nIndex;
    int nExtra;
};

struct Panel_1405FA7A0
{
    char pad00[0x558];
    int nCount;                         // 0x558
    char pad55C[0xDC8 - 0x55C];
    Widget_1405FA7A0* apWidgets[8];     // 0xDC8
    Widget_1405FA7A0* apAlternates[8];  // 0xE08
    char padE48[0x40];
    bool abActive[8];                   // 0xE88

// The input, handed over as one pointer by value.
struct InputRef_1405FA7A0
{
    void* p;                             // 0x00
};

    Slot_1405FA7A0 sub_00000001405FA7A0(InputRef_1405FA7A0 tInput);
};

__forceinline bool UseFirst_1405FA7A0()
{
    UI* pSettings = g_0000000141E076A8;
    if (pSettings)
        return pSettings->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// Offers the input to each active slot (its widget, or the alternate when the widget lacks the current
// layout's part) and returns the first slot that takes it.
// 0x00000001405FA7A0
Slot_1405FA7A0 Panel_1405FA7A0::sub_00000001405FA7A0(InputRef_1405FA7A0 tInput)
{
    void* const pInput = tInput.p;
    Slot_1405FA7A0 tResult = {-1, -1};
    for (int i = 0; i < nCount; ++i)
    {
        if (!abActive[i])
            continue;
        Widget_1405FA7A0* pWidget = apWidgets[i];
        bool bHas = UseFirst_1405FA7A0() ? pWidget->pFirst != 0 : pWidget->pSecond != 0;
        if (!bHas)
            pWidget = apAlternates[i];
        if (pWidget->HandleInput(pInput))
        {
            Slot_1405FA7A0 tFound = { i, 0 };
            tResult = tFound;
            break;
        }
    }
    return tResult;
}

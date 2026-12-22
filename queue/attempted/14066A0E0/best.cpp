struct Settings_14066A0E0
{
    char pad00[0xB9];
    bool bOption;                       // 0xB9
};
extern Settings_14066A0E0* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct Widget_14066A0E0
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
struct Slot_14066A0E0
{
    int nIndex;
    int nExtra;
};

struct Panel_14066A0E0
{
    char pad00[0x558];
    int nCount;                         // 0x558
    char pad55C[0xDC8 - 0x55C];
    Widget_14066A0E0* apWidgets[8];     // 0xDC8
    Widget_14066A0E0* apAlternates[8];  // 0xE08
    char padE48[0x40];
    bool abActive[8];                   // 0xE88

    Slot_14066A0E0 sub_000000014066A0E0(void* pInput);
};

__forceinline bool UseFirst_14066A0E0()
{
    Settings_14066A0E0* pSettings = g_0000000141EF6910;
    return pSettings ? pSettings->bOption : g_0000000141EDE590 > 0.0f;
}

// Offers the input to each active slot (its widget, or the alternate when the widget lacks the current
// layout's part) and returns the first slot that takes it.
// 0x000000014066A0E0
Slot_14066A0E0 Panel_14066A0E0::sub_000000014066A0E0(void* pInput)
{
    Slot_14066A0E0 tResult;
    *(long long*)&tResult = -1;
    for (int i = 0; i < nCount; ++i)
    {
        if (!abActive[i])
            continue;
        Widget_14066A0E0* pWidget = apWidgets[i];
        bool bHas = UseFirst_14066A0E0() ? pWidget->pFirst != 0 : pWidget->pSecond != 0;
        if (!bHas)
            pWidget = apAlternates[i];
        if (pWidget->HandleInput(pInput))
        {
            Slot_14066A0E0 tFound = { i, 0 };
            tResult = tFound;
            break;
        }
    }
    return tResult;
}

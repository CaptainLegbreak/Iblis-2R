// Passes the value to every option control of the panel, then refreshes and reloads the panel.

struct Control_140CE8EF0
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void Apply(void* pValue);       // slot 6
};

struct Widget
{
    char aUnk000[0x188];
    Control_140CE8EF0** pControls;          // 0x188
    unsigned long long nControls;           // 0x190
};

void sub_00000001400A73A0();   // 0x00000001400A73A0
void sub_0000000140CE8A40(Widget* pPanel);   // 0x0000000140CE8A40

// 0x0000000140CE8EF0
void sub_0000000140CE8EF0(Widget* pPanel, void* pValue)
{
    Control_140CE8EF0** pEnd = pPanel->pControls + pPanel->nControls;
    for (Control_140CE8EF0** pIt = pPanel->pControls; pIt != pEnd; ++pIt)
        (*pIt)->Apply(pValue);
    sub_00000001400A73A0();
    sub_0000000140CE8A40(pPanel);
}

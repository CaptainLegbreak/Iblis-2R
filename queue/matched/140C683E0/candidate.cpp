// Passes the value to every option control of the panel, then refreshes and reloads the panel.

struct Control_140C683E0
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
    char aUnk000[0x180];
    Control_140C683E0** pControls;          // 0x188
    unsigned long long nControls;           // 0x190
};

void sub_0000000140096980();   // 0x0000000140096980
void sub_0000000140C67F30(Widget* pPanel);   // 0x0000000140C67F30

// 0x0000000140C683E0
void sub_0000000140C683E0(Widget* pPanel, void* pValue)
{
    Control_140C683E0** pEnd = pPanel->pControls + pPanel->nControls;
    for (Control_140C683E0** pIt = pPanel->pControls; pIt != pEnd; ++pIt)
        (*pIt)->Apply(pValue);
    sub_0000000140096980();
    sub_0000000140C67F30(pPanel);
}

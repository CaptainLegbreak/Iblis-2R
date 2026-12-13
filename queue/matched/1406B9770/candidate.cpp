struct Label {
    const char* text;
    unsigned long long length;
};
struct sub_00000001406B9730_Owner {
    char pad[1368];
    Label label;
    char gap[1312];
    int nCycle;
};
struct UI {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void notify(Label*) = 0;
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
void sub_00000001406B97E0(sub_00000001406B9730_Owner* pThis); // 0x00000001406B97E0

// 0x00000001406B9770
void sub_00000001406B9770(sub_00000001406B9730_Owner* pThis)
{
    pThis->nCycle = (pThis->nCycle + 1) % 3;
    sub_00000001406B97E0(pThis);
    Label* label = &pThis->label;
    if (label->text && pThis->label.length && g_0000000141EF6910)
        g_0000000141EF6910->notify(label);
}

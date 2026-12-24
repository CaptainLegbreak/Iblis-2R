struct Label {
    const char* text;
    unsigned long long length;
};
struct sub_0000000140649F80_Owner {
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
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
void sub_000000014064A030(sub_0000000140649F80_Owner* pThis); // 0x000000014064A030

// 0x0000000140649FC0
void sub_0000000140649FC0(sub_0000000140649F80_Owner* pThis)
{
    pThis->nCycle = (pThis->nCycle + 1) % 3;
    sub_000000014064A030(pThis);
    Label* label = &pThis->label;
    if (label->text && pThis->label.length && g_0000000141E076A8)
        g_0000000141E076A8->notify(label);
}

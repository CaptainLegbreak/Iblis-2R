class Iface140F2ABD0
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
    virtual void Virtual6();
    virtual void Virtual7();
    virtual void Virtual8();
    virtual void Virtual9();
    virtual void Virtual10(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, bool b7);
};

// 0x0000000140F2ABD0
void sub_0000000140F2ABD0(Iface140F2ABD0* pThis, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, bool b7)
{
    pThis->Virtual10(p1, p2, p3, p4, p5, p6, b7);
}

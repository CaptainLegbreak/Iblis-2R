class Obj140FC1CB0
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
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14(void* p, float fX, float fY);

    float fX;
    float fY;
};

// 0x0000000140FC1CB0
void sub_0000000140FC1CB0(Obj140FC1CB0* pThis, void* p)
{
    pThis->Virtual14(p, pThis->fX, pThis->fY);
}

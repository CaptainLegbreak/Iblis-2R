// Calls 0x1419FEEA0 with a pointer to the interface's Virtual9 (a vcall thunk), no context and the addresses of
// the two arguments.

struct sub_0000000141A357F0_Interface
{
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
};

typedef void (sub_0000000141A357F0_Interface::*sub_0000000141A357F0_Method)();

void* sub_00000001419FEEA0(void* pObject, sub_0000000141A357F0_Method pfMethod, void* pContext, void** ppFirst, void** ppSecond);   // 0x00000001419FEEA0

// 0x0000000141A357F0
void* sub_0000000141A357F0(void* pObject, void* pFirst, void* pSecond)
{
    return sub_00000001419FEEA0(pObject, &sub_0000000141A357F0_Interface::Virtual9, nullptr, &pFirst, &pSecond);
}

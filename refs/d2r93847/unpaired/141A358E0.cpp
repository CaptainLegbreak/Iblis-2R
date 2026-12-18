// Calls 0x141A0B7D0 with a pointer to the interface's Virtual16 (a vcall thunk), no context and the address of
// the value.

struct sub_0000000141A358E0_Interface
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
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
};

typedef void (sub_0000000141A358E0_Interface::*sub_0000000141A358E0_Method)();

void* sub_0000000141A0B7D0(void* pObject, sub_0000000141A358E0_Method pfMethod, void* pContext, void** ppValue);   // 0x0000000141A0B7D0

// 0x0000000141A358E0
void* sub_0000000141A358E0(void* pObject, void* pValue)
{
    return sub_0000000141A0B7D0(pObject, &sub_0000000141A358E0_Interface::Virtual16, nullptr, &pValue);
}

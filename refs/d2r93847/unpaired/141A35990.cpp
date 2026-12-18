// Calls 0x141A0B7D0 with a pointer to the interface's Virtual12 (a vcall thunk), no context and the address of
// the value.

struct sub_0000000141A35990_Interface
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
};

typedef void (sub_0000000141A35990_Interface::*sub_0000000141A35990_Method)();

void* sub_0000000141A0B7D0(void* pObject, sub_0000000141A35990_Method pfMethod, void* pContext, void** ppValue);   // 0x0000000141A0B7D0

// 0x0000000141A35990
void* sub_0000000141A35990(void* pObject, void* pValue)
{
    return sub_0000000141A0B7D0(pObject, &sub_0000000141A35990_Interface::Virtual12, nullptr, &pValue);
}

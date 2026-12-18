// Calls 0x141A0B7D0 with a pointer to the interface's Virtual5 (a vcall thunk), no context and the address of
// the value.

struct sub_0000000141A239F0_Interface
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4();
    virtual void Virtual5();
};

typedef void (sub_0000000141A239F0_Interface::*sub_0000000141A239F0_Method)();

void* sub_0000000141A0B7D0(void* pObject, sub_0000000141A239F0_Method pfMethod, void* pContext, void** ppValue);   // 0x0000000141A0B7D0

// 0x0000000141A239F0
void* sub_0000000141A239F0(void* pObject, void* pValue)
{
    return sub_0000000141A0B7D0(pObject, &sub_0000000141A239F0_Interface::Virtual5, nullptr, &pValue);
}

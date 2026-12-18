// Calls 0x1419FEEA0 with a pointer to the interface's Virtual1 (a vcall thunk), no context and the addresses of
// the two arguments.

struct sub_0000000141A1F070_Interface
{
    virtual void Virtual0();
    virtual void Virtual1();
};

typedef void (sub_0000000141A1F070_Interface::*sub_0000000141A1F070_Method)();

void* sub_00000001419FEEA0(void* pObject, sub_0000000141A1F070_Method pfMethod, void* pContext, void** ppFirst, void** ppSecond);   // 0x00000001419FEEA0

// 0x0000000141A1F070
void* sub_0000000141A1F070(void* pObject, void* pFirst, void* pSecond)
{
    return sub_00000001419FEEA0(pObject, &sub_0000000141A1F070_Interface::Virtual1, nullptr, &pFirst, &pSecond);
}

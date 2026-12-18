// Calls 0x141A048F0 with a pointer to the interface's Virtual3 (a vcall thunk), no context and the address of the id.

struct sub_0000000141A09260_Interface
{
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
};

typedef void (sub_0000000141A09260_Interface::*sub_0000000141A09260_Method)();

void* sub_0000000141A048F0(void* pObject, sub_0000000141A09260_Method pfMethod, void* pContext, unsigned short* pId);   // 0x0000000141A048F0

// 0x0000000141A09260
void* sub_0000000141A09260(void* pObject, unsigned short nId)
{
    return sub_0000000141A048F0(pObject, &sub_0000000141A09260_Interface::Virtual3, nullptr, &nId);
}

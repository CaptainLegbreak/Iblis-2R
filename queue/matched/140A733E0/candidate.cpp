class Iface140AED170
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2(void* pArg);
};

// 0x0000000140A733E0
void sub_0000000140A733E0(void* pThis, Iface140AED170* pObject)
{
    pObject->Virtual2(pThis);
}

class Iface140A60AA0
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
};

// 0x0000000140A60AA0
void sub_0000000140A60AA0(void* pThis, Iface140A60AA0* pObject)
{
    if (pObject)
        pObject->Virtual2();
}

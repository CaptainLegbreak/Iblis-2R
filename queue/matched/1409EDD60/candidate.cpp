class Iface140A60AA0
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
};

// 0x00000001409EDD60
void sub_00000001409EDD60(void* pThis, Iface140A60AA0* pObject)
{
    if (pObject)
        pObject->Virtual2();
}

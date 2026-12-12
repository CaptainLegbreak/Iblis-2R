class Iface140F506D0
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
};

// 0x0000000140F506D0
void sub_0000000140F506D0(char* pThis)
{
    Iface140F506D0* pObject = *(Iface140F506D0**)(pThis + 0x10);
    if (pObject)
        pObject->Virtual2();
}

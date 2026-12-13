class Iface140F506F0
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
};

// 0x0000000140F506F0
void sub_0000000140F506F0(char* pThis)
{
    Iface140F506F0* pObject = *(Iface140F506F0**)(pThis + 0x10);
    if (pObject)
        pObject->Virtual3();
}

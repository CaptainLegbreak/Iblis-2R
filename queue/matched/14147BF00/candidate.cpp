class Iface14150A540
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
};

// 0x000000014147BF00
void sub_000000014147BF00(Iface14150A540** ppObject)
{
    Iface14150A540* pObject = *ppObject;
    if (pObject)
        pObject->Virtual2();
}

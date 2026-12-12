class Iface140A29FF0
{
public:
    virtual void Virtual0();
    virtual void Virtual1();
    virtual void Virtual2();
    virtual void Virtual3();
    virtual void Virtual4(void* p);
};

// 0x0000000140A29FF0
void sub_0000000140A29FF0(char* pThis, void* p2)
{
    if (p2)
        (*(Iface140A29FF0**)(pThis + 0x10))->Virtual4(p2);
}

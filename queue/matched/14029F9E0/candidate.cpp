class sub_000000014029F9E0_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pArg);
};

struct sub_000000014029F9E0_Binding
{
    sub_000000014029F9E0_Iface* pTarget;
    void* pArg;
};

// 0x000000014029F9E0
void sub_000000014029F9E0(sub_000000014029F9E0_Binding* pBinding)
{
    pBinding->pTarget->Slot4(pBinding->pArg);
}

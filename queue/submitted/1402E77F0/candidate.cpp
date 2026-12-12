class sub_00000001402E77F0_Iface
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pArg);
};

struct sub_00000001402E77F0_Binding
{
    sub_00000001402E77F0_Iface* pTarget;
    void* pArg;
};

// 0x00000001402E77F0
void sub_00000001402E77F0(sub_00000001402E77F0_Binding* pBinding)
{
    pBinding->pTarget->Slot4(pBinding->pArg);
}

struct sub_0000000141395DB0Res
{
    void* p0;
    void* p8;
};

struct sub_0000000141395DB0Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual sub_0000000141395DB0Res Slot3();
};

struct sub_0000000141395DB0Strc
{
    char pad0[0x18];
    sub_0000000141395DB0Iface* pIface;
    sub_0000000141395DB0Res Get();
};

// 0x0000000141395DB0
sub_0000000141395DB0Res sub_0000000141395DB0Strc::Get()
{
    return pIface->Slot3();
}

struct sub_0000000141395D90Res
{
    void* p0;
    void* p8;
};

struct sub_0000000141395D90Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual sub_0000000141395D90Res Slot4();
};

struct sub_0000000141395D90Strc
{
    char pad0[0x18];
    sub_0000000141395D90Iface* pIface;
    sub_0000000141395D90Res Get();
};

// 0x0000000141395D90
sub_0000000141395D90Res sub_0000000141395D90Strc::Get()
{
    return pIface->Slot4();
}

struct sub_0000000141306F30Res
{
    void* p0;
    void* p8;
};

struct sub_0000000141306F30Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual sub_0000000141306F30Res Slot4();
};

struct sub_0000000141306F30Strc
{
    char pad0[0x18];
    sub_0000000141306F30Iface* pIface;
    sub_0000000141306F30Res Get();
};

// 0x0000000141306F30
sub_0000000141306F30Res sub_0000000141306F30Strc::Get()
{
    return pIface->Slot4();
}

struct sub_0000000141306F50Res
{
    void* p0;
    void* p8;
};

struct sub_0000000141306F50Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual sub_0000000141306F50Res Slot3();
};

struct sub_0000000141306F50Strc
{
    char pad0[0x18];
    sub_0000000141306F50Iface* pIface;
    sub_0000000141306F50Res Get();
};

// 0x0000000141306F50
sub_0000000141306F50Res sub_0000000141306F50Strc::Get()
{
    return pIface->Slot3();
}

struct sub_00000001413AE880Res
{
    void* p0;
    void* p8;
};

struct sub_00000001413AE880Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual sub_00000001413AE880Res Slot3();
};

struct sub_00000001413AE880Strc
{
    char pad0[0x8];
    sub_00000001413AE880Iface* pIface;
    sub_00000001413AE880Res Get();
};

// 0x00000001413AE880
sub_00000001413AE880Res sub_00000001413AE880Strc::Get()
{
    return pIface->Slot3();
}

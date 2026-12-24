struct sub_000000014131F240Res
{
    void* p0;
    void* p8;
};

struct sub_000000014131F240Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual sub_000000014131F240Res Slot3();
};

struct sub_000000014131F240Strc
{
    char pad0[0x8];
    sub_000000014131F240Iface* pIface;
    sub_000000014131F240Res Get();
};

// 0x000000014131F240
sub_000000014131F240Res sub_000000014131F240Strc::Get()
{
    return pIface->Slot3();
}

struct sub_000000014118A480Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};

struct sub_000000014118A480Strc
{
    char pad0[0x18];
    sub_000000014118A480Iface* pIface;
    int nType;
};

// 0x000000014118A480
bool sub_000000014118A480(sub_000000014118A480Strc* p)
{
    return p->nType != 1 || p->pIface->Slot4();
}

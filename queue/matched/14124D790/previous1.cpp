struct sub_000000014124D790Iface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};

struct sub_000000014124D790Strc
{
    char pad0[0x18];
    sub_000000014124D790Iface* pIface;
    int nType;
};

// 0x000000014124D790
bool sub_000000014124D790(sub_000000014124D790Strc* p)
{
    return p->nType != 2 || p->pIface->Slot4();
}

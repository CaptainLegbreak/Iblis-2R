struct sub_0000000141098220Iface
{
    virtual void Slot0();
    virtual void Slot1(const int* pId);
};

// The member at +8 is either the object itself or, with the low bit set, a tagged pointer to it.
union sub_0000000141098220Holder
{
    unsigned char bTag;
    unsigned long long nTagged;
};

struct sub_0000000141098220Strc
{
    void* pUnk0;
    sub_0000000141098220Holder holder;
};

// 0x0000000141098220
void sub_0000000141098220(sub_0000000141098220Strc* p)
{
    int nId = 0x1393;
    sub_0000000141098220Holder* pHolder = &p->holder;
    sub_0000000141098220Iface* pObject = (sub_0000000141098220Iface*)pHolder;
    if (pHolder->bTag & 1)
        pObject = (sub_0000000141098220Iface*)(pHolder->nTagged & ~1ull);
    pObject->Slot1(&nId);
}

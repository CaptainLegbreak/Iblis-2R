struct sub_000000014111C950Iface
{
    virtual void Slot0();
    virtual void Slot1(const int* pId);
};

// The member at +8 is either the object itself or, with the low bit set, a tagged pointer to it.
union sub_000000014111C950Holder
{
    unsigned char bTag;
    unsigned long long nTagged;
};

struct sub_000000014111C950Strc
{
    void* pUnk0;
    sub_000000014111C950Holder holder;
};

// 0x000000014111C950
void sub_000000014111C950(sub_000000014111C950Strc* p)
{
    int nId = 0x1393;
    sub_000000014111C950Holder* pHolder = &p->holder;
    sub_000000014111C950Iface* pObject = (sub_000000014111C950Iface*)pHolder;
    if (pHolder->bTag & 1)
        pObject = (sub_000000014111C950Iface*)(pHolder->nTagged & ~1ull);
    pObject->Slot1(&nId);
}

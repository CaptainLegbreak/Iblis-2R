struct sub_000000014092A680Iface
{
    virtual void Slot0();
    virtual void Slot1();
};

struct sub_000000014092A680Tagged
{
    union
    {
        unsigned long long nValue;
        unsigned char nLow;
    };

    sub_000000014092A680Iface* Get()
    {
        if (nLow & 1)
            return (sub_000000014092A680Iface*)(nValue & ~1ull);
        return (sub_000000014092A680Iface*)this;
    }
};

struct sub_000000014092A680Strc
{
    void* p0;
    sub_000000014092A680Tagged tObj;
};

// 0x000000014092A680
bool sub_000000014092A680(sub_000000014092A680Strc* p)
{
    p->tObj.Get()->Slot1();
    return true;
}

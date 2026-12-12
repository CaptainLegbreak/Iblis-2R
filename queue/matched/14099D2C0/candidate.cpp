struct sub_000000014099D2C0Iface
{
    virtual void Slot0();
    virtual void Slot1();
};

struct sub_000000014099D2C0Tagged
{
    union
    {
        unsigned long long nValue;
        unsigned char nLow;
    };

    sub_000000014099D2C0Iface* Get()
    {
        if (nLow & 1)
            return (sub_000000014099D2C0Iface*)(nValue & ~1ull);
        return (sub_000000014099D2C0Iface*)this;
    }
};

struct sub_000000014099D2C0Strc
{
    void* p0;
    sub_000000014099D2C0Tagged tObj;
};

// 0x000000014099D2C0
bool sub_000000014099D2C0(sub_000000014099D2C0Strc* p)
{
    p->tObj.Get()->Slot1();
    return true;
}

struct Sink_140B291E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(unsigned long long n);
};

struct Obj_140B291E0
{
    char pad[0x18];
    Sink_140B291E0 sink;
    char pad2[0x40 - 0x20];
    unsigned long long nRequested;
    char pad3[8];
    unsigned long long nAlignMask;
    void Request(unsigned long long n);
};

// 0x0000000140B291E0
void Obj_140B291E0::Request(unsigned long long n)
{
    nRequested = n;
    unsigned long long nMask = nAlignMask;
    reinterpret_cast<Sink_140B291E0*>(reinterpret_cast<char*>(this) + 0x18)->v5((n + nMask) & ~nMask);
}

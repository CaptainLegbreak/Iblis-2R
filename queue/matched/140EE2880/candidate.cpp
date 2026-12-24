struct Pair140EE2880
{
    void* p0;                               // 0x00
    int n8;                                 // 0x08
};
struct Value140F66BB0
{
    void* p0;
    int n8;
    Value140F66BB0(const Pair140EE2880& t) : p0(t.p0), n8(t.n8) {}
};

struct Obj140EE2880
{
    char pad0[0x70];
    void* p70;
    int n78;

    Value140F66BB0 GetValue() const;
};

// 0x0000000140EE2880
Value140F66BB0 Obj140EE2880::GetValue() const
{
    return Pair140EE2880{ p70, n78 };
}

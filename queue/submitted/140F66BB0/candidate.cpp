struct Pair140F66BB0
{
    void* p0;                               // 0x00
    int n8;                                 // 0x08
};
struct Value140F66BB0
{
    void* p0;
    int n8;
    Value140F66BB0(const Pair140F66BB0& t) : p0(t.p0), n8(t.n8) {}
};

struct Obj140F66BB0
{
    char pad0[0x70];
    void* p70;
    int n78;

    Value140F66BB0 GetValue() const;
};

// 0x0000000140F66BB0
Value140F66BB0 Obj140F66BB0::GetValue() const
{
    return Pair140F66BB0{ p70, n78 };
}

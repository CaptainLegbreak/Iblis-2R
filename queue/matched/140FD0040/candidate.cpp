// Forwards five 16-byte values to 0x140FCDAC0, each tagged with its type (0x22, 0x21, 0x21, 0x1F, 0x19).
struct Value_140FD0040
{
    unsigned long long a;
    int b;
    int c;
    Value_140FD0040(const Value_140FD0040& o) : a(o.a), b(o.b), c(o.c) {}
};

struct Typed_140FD0040
{
    Value_140FD0040 tValue;
    int nType;
    Typed_140FD0040(const Value_140FD0040& tIn, int nTypeIn) : tValue(tIn), nType(nTypeIn) {}
};

void sub_0000000140FCDAC0(void* pContext, void* pExtra, const Typed_140FD0040* p1, const Typed_140FD0040* p2, const Typed_140FD0040* p3, const Typed_140FD0040* p4, const Typed_140FD0040* p5);   // 0x0000000140FCDAC0

// 0x0000000140FD0040
void sub_0000000140FD0040(const Value_140FD0040& t1, void* pContext, const Value_140FD0040& t2, const Value_140FD0040& t3,
    const Value_140FD0040& t4, const Value_140FD0040& t5, void* pExtra)
{
    Typed_140FD0040 a1(t1, 0x22);
    Typed_140FD0040 a2(t2, 0x21);
    Typed_140FD0040 a3(t3, 0x21);
    Typed_140FD0040 a4(t4, 0x1F);
    Typed_140FD0040 a5(t5, 0x19);
    sub_0000000140FCDAC0(pContext, pExtra, &a1, &a2, &a3, &a4, &a5);
}

// Forwards five 16-byte values to 0x140F49F00, each tagged with its type (0x22, 0x21, 0x21, 0x1F, 0x19).
struct Value_140F4BF30
{
    unsigned long long a;
    int b;
    int c;
    Value_140F4BF30(const Value_140F4BF30& o) : a(o.a), b(o.b), c(o.c) {}
};

struct Typed_140F4BF30
{
    Value_140F4BF30 tValue;
    int nType;
    Typed_140F4BF30(const Value_140F4BF30& tIn, int nTypeIn) : tValue(tIn), nType(nTypeIn) {}
};

void sub_0000000140F49F00(void* pContext, void* pExtra, const Typed_140F4BF30* p1, const Typed_140F4BF30* p2, const Typed_140F4BF30* p3, const Typed_140F4BF30* p4, const Typed_140F4BF30* p5);   // 0x0000000140F49F00

// 0x0000000140F4BF30
void sub_0000000140F4BF30(const Value_140F4BF30& t1, void* pContext, const Value_140F4BF30& t2, const Value_140F4BF30& t3,
    const Value_140F4BF30& t4, const Value_140F4BF30& t5, void* pExtra)
{
    Typed_140F4BF30 a1(t1, 0x22);
    Typed_140F4BF30 a2(t2, 0x21);
    Typed_140F4BF30 a3(t3, 0x21);
    Typed_140F4BF30 a4(t4, 0x1F);
    Typed_140F4BF30 a5(t5, 0x19);
    sub_0000000140F49F00(pContext, pExtra, &a1, &a2, &a3, &a4, &a5);
}

struct Box_140F1D5D0
{
    unsigned long long n00;     // 0x00
    unsigned int n08;           // 0x08
    unsigned int n0C;           // 0x0C

    Box_140F1D5D0(const Box_140F1D5D0& tOther) : n00(tOther.n00), n08(tOther.n08), n0C(tOther.n0C) {}
};

struct Triple_140F1D5D0
{
    unsigned long long n00;     // 0x00
    unsigned int n08;           // 0x08

    Triple_140F1D5D0(const Triple_140F1D5D0& tOther) : n00(tOther.n00), n08(tOther.n08) {}
};

int sub_0000000140F1CD00(Box_140F1D5D0 tFirst, Box_140F1D5D0 tSecond, void* p3, void* p4, void* p5, Triple_140F1D5D0 tSixth, bool b7);   // 0x0000000140F1CD00
// iblis: differs the two boxes and the triple are passed by value; the callee receives the addresses of copies

// Forwards its arguments, without the first, to 0x140F1CD00.
// 0x0000000140F1D5D0
int sub_0000000140F1D5D0(void* pUnused, Box_140F1D5D0 tFirst, Box_140F1D5D0 tSecond, void* p3, void* p4, void* p5, Triple_140F1D5D0 tSixth, bool b7)
{
    return sub_0000000140F1CD00(tFirst, tSecond, p3, p4, p5, tSixth, b7);
}

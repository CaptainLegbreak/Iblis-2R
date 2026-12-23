// Builds a callable from its bound captures: a protobuf message that starts empty and merges the source's,
// followed by a counted value that starts at 1 and is then copied.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E8660[];   // 0x00000001417E8660
extern void* g_00000001417BFDD0[];   // 0x00000001417BFDD0

struct Message_0000000141260FD0
{
    void MergeFrom(const Message_0000000141260FD0& from);   // 0x0000000141260FD0
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Bound_141125400
{
    Message_0000000141260FD0 tMessage;             // 0x00
    unsigned long long nValue;              // 0x20

    void CopyFrom(const Bound_141125400& other)
    {
        tMessage.pVtbl = (const char*)g_00000001417E8660;
        tMessage.p08 = 0;
        tMessage.p10 = 0;
        tMessage.p18 = 0;
        (&tMessage)->MergeFrom(*(const Message_0000000141260FD0*)(&other.tMessage));
        nValue = 1;
        sub_000000014008F8C0(&nValue, &other.nValue);
    }
};

struct Callable_141125400
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_141125400 tBound;  // 0x08

    Callable_141125400(const Bound_141125400& other);
};

// 0x0000000141125400
Callable_141125400::Callable_141125400(const Bound_141125400& other)
{
    pVtbl = g_0000000141717548;
    tBound.CopyFrom(other);
    pVtbl = g_00000001417BFDD0;
}

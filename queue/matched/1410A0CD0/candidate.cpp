// Builds a callable from its bound captures: a protobuf message that starts empty and merges the source's,
// followed by a counted value that starts at 1 and is then copied.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416FB030[];   // 0x00000001416FB030
extern void* g_00000001416D2790[];   // 0x00000001416D2790

struct Message_00000001411DC630
{
    void MergeFrom(const Message_00000001411DC630& from);   // 0x00000001411DC630
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Bound_1410A0CD0
{
    Message_00000001411DC630 tMessage;             // 0x00
    unsigned long long nValue;              // 0x20

    void CopyFrom(const Bound_1410A0CD0& other)
    {
        tMessage.pVtbl = (const char*)g_00000001416FB030;
        tMessage.p08 = 0;
        tMessage.p10 = 0;
        tMessage.p18 = 0;
        (&tMessage)->MergeFrom(*(const Message_00000001411DC630*)(&other.tMessage));
        nValue = 1;
        sub_000000014007FF80(&nValue, &other.nValue);
    }
};

struct Callable_1410A0CD0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_1410A0CD0 tBound;  // 0x08

    Callable_1410A0CD0(const Bound_1410A0CD0& other);
};

// 0x00000001410A0CD0
Callable_1410A0CD0::Callable_1410A0CD0(const Bound_1410A0CD0& other)
{
    pVtbl = g_000000014162B7F8;
    tBound.CopyFrom(other);
    pVtbl = g_00000001416D2790;
}

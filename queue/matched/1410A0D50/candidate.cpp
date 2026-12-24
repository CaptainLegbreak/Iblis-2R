// Builds a callable from its bound captures: a pointer, then a protobuf message that starts empty and merges the
// source's, followed by a second pointer.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416FB328[];   // 0x00000001416FB328
extern void* g_00000001416D27C0[];   // 0x00000001416D27C0
struct Message_00000001411DB060
{
    void MergeFrom(const Message_00000001411DB060& from);   // 0x00000001411DB060
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10
    char aFields[0x10];                     // 0x18
};


struct Tail_1410A0D50
{
    Message_00000001411DB060 tMessage;             // 0x00
    void* pExtra;                           // 0x28

    void CopyFrom(const Tail_1410A0D50& other)
    {
        tMessage.pVtbl = (const char*)g_00000001416FB328;
        tMessage.p08 = 0;
        tMessage.n10 = 0;
        (&tMessage)->MergeFrom(*(const Message_00000001411DB060*)(&other.tMessage));
        pExtra = other.pExtra;
    }
};

struct Bound_1410A0D50
{
    void* pFirst;                           // 0x00
    Tail_1410A0D50 tTail;                   // 0x08
};

struct Callable_1410A0D50
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_1410A0D50 tBound;  // 0x08

    Callable_1410A0D50(const Bound_1410A0D50& other);
};

// 0x00000001410A0D50
Callable_1410A0D50::Callable_1410A0D50(const Bound_1410A0D50& other)
{
    pVtbl = g_000000014162B7F8;
    tBound.pFirst = other.pFirst;
    tBound.tTail.CopyFrom(other.tTail);
    pVtbl = g_00000001416D27C0;
}

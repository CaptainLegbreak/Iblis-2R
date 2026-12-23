// Builds a callable from its bound captures: a pointer, then a protobuf message that starts empty and merges the
// source's, followed by a second pointer.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E88C0[];   // 0x00000001417E88C0
extern void* g_00000001417BFD70[];   // 0x00000001417BFD70
struct Message_000000014125FA00
{
    void MergeFrom(const Message_000000014125FA00& from);   // 0x000000014125FA00
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10
    char aFields[0x10];                     // 0x18
};


struct Tail_141125480
{
    Message_000000014125FA00 tMessage;             // 0x00
    void* pExtra;                           // 0x28

    void CopyFrom(const Tail_141125480& other)
    {
        tMessage.pVtbl = (const char*)g_00000001417E88C0;
        tMessage.p08 = 0;
        tMessage.n10 = 0;
        (&tMessage)->MergeFrom(*(const Message_000000014125FA00*)(&other.tMessage));
        pExtra = other.pExtra;
    }
};

struct Bound_141125480
{
    void* pFirst;                           // 0x00
    Tail_141125480 tTail;                   // 0x08
};

struct Callable_141125480
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_141125480 tBound;  // 0x08

    Callable_141125480(const Bound_141125480& other);
};

// 0x0000000141125480
Callable_141125480::Callable_141125480(const Bound_141125480& other)
{
    pVtbl = g_0000000141717548;
    tBound.pFirst = other.pFirst;
    tBound.tTail.CopyFrom(other.tTail);
    pVtbl = g_00000001417BFD70;
}

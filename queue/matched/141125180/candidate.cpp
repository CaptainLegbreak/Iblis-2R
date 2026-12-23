// Copies a callable into the given storage. Its bound captures are: a pointer, then a protobuf message that starts empty and merges the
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


struct Tail_141125180
{
    Message_000000014125FA00 tMessage;             // 0x00
    void* pExtra;                           // 0x28

    void CopyFrom(const Tail_141125180& other)
    {
        tMessage.pVtbl = (const char*)g_00000001417E88C0;
        tMessage.p08 = 0;
        tMessage.n10 = 0;
        (&tMessage)->MergeFrom(*(const Message_000000014125FA00*)(&other.tMessage));
        pExtra = other.pExtra;
    }
};

struct Bound_141125180
{
    void* pFirst;                           // 0x00
    Tail_141125180 tTail;                   // 0x08
};

struct Callable_141125180
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_141125180 tBound;  // 0x08
};

// 0x0000000141125180
Callable_141125180* sub_0000000141125180(const Callable_141125180* pThis, Callable_141125180* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tBound.pFirst = pThis->tBound.pFirst;
    pWhere->tBound.tTail.CopyFrom(pThis->tBound.tTail);
    pWhere->pVtbl = g_00000001417BFD70;
    return pWhere;
}

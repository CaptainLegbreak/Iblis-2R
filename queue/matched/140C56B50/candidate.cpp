#include <new>

struct Payload_14113D830
{
    void* aData[2];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
struct String_000000014005D060
{
    void* aData[2];

    String_000000014005D060(const String_000000014005D060& other);   // 0x000000014005D060
};
typedef unsigned long long size_t;
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790018[];   // 0x0000000141790018

struct Bound_140C56B50
{
    String_000000014005D060 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_14113D830 tSecond;              // 0x28
};
struct Event140C56B50
{
    void** pVTable;                         // 0x00
    Bound_140C56B50 tBound;                 // 0x08
};

__forceinline void CopyBound_140C56B50(Bound_140C56B50* pTo, const Bound_140C56B50* pFrom)
{
    new (&pTo->tFirst) String_000000014005D060(pFrom->tFirst);
    new (&pTo->tSecond) Payload_14113D830(pFrom->tSecond);
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140C56B50
Event140C56B50* sub_0000000140C56B50(const Event140C56B50* pThis, Event140C56B50* pWhere)
{
    const Bound_140C56B50* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C56B50(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_0000000141790018;
    return pWhere;
}

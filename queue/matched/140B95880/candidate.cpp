#include <new>

struct Payload_1410B91F0
{
    void* aData[2];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
struct String_000000014005D040
{
    void* aData[2];

    String_000000014005D040(const String_000000014005D040& other);   // 0x000000014005D040
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169F378[];   // 0x000000014169F378

struct Bound_140B95880
{
    Payload_1410B91F0 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    String_000000014005D040 tSecond;              // 0x28
};
struct Event140B95880
{
    void** pVTable;                         // 0x00
    Bound_140B95880 tBound;                 // 0x08
};

__forceinline void CopyBound_140B95880(Bound_140B95880* pTo, const Bound_140B95880* pFrom)
{
    new (&pTo->tFirst) Payload_1410B91F0(pFrom->tFirst);
    new (&pTo->tSecond) String_000000014005D040(pFrom->tSecond);
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140B95880
Event140B95880* sub_0000000140B95880(const Event140B95880* pThis, Event140B95880* pWhere)
{
    const Bound_140B95880* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140B95880(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014169F378;
    return pWhere;
}

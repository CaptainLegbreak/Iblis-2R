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
extern void* g_00000001416A2B08[];   // 0x00000001416A2B08

struct Bound_140BDB860
{
    String_000000014005D040 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_1410B91F0 tSecond;              // 0x28
};
struct Event140BDB860
{
    void** pVTable;                         // 0x00
    Bound_140BDB860 tBound;                 // 0x08
};

__forceinline void CopyBound_140BDB860(Bound_140BDB860* pTo, const Bound_140BDB860* pFrom)
{
    new (&pTo->tFirst) String_000000014005D040(pFrom->tFirst);
    new (&pTo->tSecond) Payload_1410B91F0(pFrom->tSecond);
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140BDB860
Event140BDB860* sub_0000000140BDB860(const Event140BDB860* pThis, Event140BDB860* pWhere)
{
    const Bound_140BDB860* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140BDB860(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001416A2B08;
    return pWhere;
}

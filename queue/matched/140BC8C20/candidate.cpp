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
extern void* g_00000001416A2458[];   // 0x00000001416A2458

struct Bound_140BC8C20
{
    String_000000014005D040 tFirst;               // 0x00
    char unk0x10[0x28 - 0x10];
    Payload_1410B91F0 tSecond;              // 0x28
};
struct Event140BC8C20
{
    void** pVTable;                         // 0x00
    Bound_140BC8C20 tBound;                 // 0x08
};

__forceinline void CopyBound_140BC8C20(Bound_140BC8C20* pTo, const Bound_140BC8C20* pFrom)
{
    new (&pTo->tFirst) String_000000014005D040(pFrom->tFirst);
    new (&pTo->tSecond) Payload_1410B91F0(pFrom->tSecond);
}

// Copies the callable into pWhere: both captured objects through their copy helpers, then sets the final vtable.
// 0x0000000140BC8C20
Event140BC8C20* sub_0000000140BC8C20(const Event140BC8C20* pThis, Event140BC8C20* pWhere)
{
    const Bound_140BC8C20* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140BC8C20(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001416A2458;
    return pWhere;
}

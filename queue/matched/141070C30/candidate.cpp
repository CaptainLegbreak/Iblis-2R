// The virtual copy of a callable holding a pointer and a member object: base vtable, flag, member copy, derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0490[];   // 0x00000001416D0490

struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct sub_0000000141070C30_Callable
{
    void** pVtbl;         // +0x00
    void* pValue;          // +0x08
    char aMember[0x08];   // +0x10
};

// 0x0000000141070C30
sub_0000000141070C30_Callable* sub_0000000141070C30(const sub_0000000141070C30_Callable* pThis, sub_0000000141070C30_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pValue = pThis->pValue;
    ((void*)new (pWhere->aMember) Payload_1412F4B00(*(const Payload_1412F4B00*)pThis->aMember));
    pWhere->pVtbl = g_00000001416D0490;
    return pWhere;
}

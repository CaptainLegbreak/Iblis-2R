// The virtual copy of a callable holding a pointer and a member object: base vtable, flag, member copy, derived vtable.
#include <new>

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD840[];   // 0x00000001417BD840

struct Payload_1413832F0
{
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct sub_00000001410F4F70_Callable
{
    void** pVtbl;         // +0x00
    void* pValue;          // +0x08
    char aMember[0x08];   // +0x10
};

// 0x00000001410F4F70
sub_00000001410F4F70_Callable* sub_00000001410F4F70(const sub_00000001410F4F70_Callable* pThis, sub_00000001410F4F70_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pValue = pThis->pValue;
    ((void*)new (pWhere->aMember) Payload_1413832F0(*(const Payload_1413832F0*)pThis->aMember));
    pWhere->pVtbl = g_00000001417BD840;
    return pWhere;
}

#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0520[];   // 0x00000001416D0520
struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Object_141070D70 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x0000000141070D70
Object_141070D70* sub_0000000141070D70(const Object_141070D70* pThis, Object_141070D70* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    ((void*)new (pCopy->aMember) Payload_1412F4B00(*(const Payload_1412F4B00*)pThis->aMember));
    pCopy->pVtable = g_00000001416D0520;
    return pCopy;
}

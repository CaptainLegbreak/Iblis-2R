#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CD10[];   // 0x000000014162CD10
struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Object_14007EDE0 { void** pVtable; void* pFirst; bool bSecond; void* aMember[1]; };

// 0x000000014007EDE0
Object_14007EDE0* sub_000000014007EDE0(const Object_14007EDE0* pThis, Object_14007EDE0* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    pCopy->bSecond = pThis->bSecond;
    ((void*)new (pCopy->aMember) Payload_1412F4B00(*(const Payload_1412F4B00*)pThis->aMember));
    pCopy->pVtable = g_000000014162CD10;
    return pCopy;
}

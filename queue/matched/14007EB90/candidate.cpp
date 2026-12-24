#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CD70[];   // 0x000000014162CD70
struct Payload_1412F4B00
{
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Object_14007EB90 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x000000014007EB90
Object_14007EB90* sub_000000014007EB90(const Object_14007EB90* pThis, Object_14007EB90* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    ((void*)new (pCopy->aMember) Payload_1412F4B00(*(const Payload_1412F4B00*)pThis->aMember));
    pCopy->pVtable = g_000000014162CD70;
    return pCopy;
}

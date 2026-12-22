#include <new>

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718C48[];   // 0x0000000141718C48
struct Payload_1413832F0
{
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Object_14008E610 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x000000014008E610
Object_14008E610* sub_000000014008E610(const Object_14008E610* pThis, Object_14008E610* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    ((void*)new (pCopy->aMember) Payload_1413832F0(*(const Payload_1413832F0*)pThis->aMember));
    pCopy->pVtable = g_0000000141718C48;
    return pCopy;
}

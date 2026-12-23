extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417929D8[];   // 0x00000001417929D8
unsigned long long* Payload_14113D830(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Object_141102690 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x0000000140C80FC0
Object_141102690* sub_0000000140C80FC0(const Object_141102690* pThis, Object_141102690* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    ((void*)Payload_14113D830((unsigned long long*)pCopy->aMember, (const unsigned long long*)pThis->aMember));
    pCopy->pVtable = g_00000001417929D8;
    return pCopy;
}

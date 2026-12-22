extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C5840[];   // 0x00000001417C5840
void* sub_000000014113D8F0(void* pDest, const void* pSource);   // 0x000000014113D8F0

struct Object_14113D790 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x000000014113D790
Object_14113D790* sub_000000014113D790(const Object_14113D790* pThis, Object_14113D790* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    sub_000000014113D8F0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_00000001417C5840;
    return pCopy;
}

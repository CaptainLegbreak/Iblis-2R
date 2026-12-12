extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718D10[];   // 0x0000000141718D10
void* sub_000000014006B8F0(void* pDest, const void* pSource);   // 0x000000014006B8F0

struct Object_14008E810 { void** pVtable; void* pFirst; bool bSecond; void* aMember[1]; };

// 0x000000014008E810
Object_14008E810* sub_000000014008E810(const Object_14008E810* pThis, Object_14008E810* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    pCopy->bSecond = pThis->bSecond;
    sub_000000014006B8F0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_0000000141718D10;
    return pCopy;
}

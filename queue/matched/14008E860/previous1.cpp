extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718D10[];   // 0x0000000141718D10
void* sub_000000014008D6F0(void* pDest, const void* pSource);   // 0x000000014008D6F0

struct Object_14008E860 { void** pVtable; void* pFirst; bool bSecond; void* aMember[1]; };

// 0x000000014008E860
Object_14008E860* sub_000000014008E860(const Object_14008E860* pThis, Object_14008E860* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    pCopy->bSecond = pThis->bSecond;
    sub_000000014008D6F0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_0000000141718D10;
    return pCopy;
}

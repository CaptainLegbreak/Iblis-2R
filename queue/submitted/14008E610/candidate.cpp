extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718C48[];   // 0x0000000141718C48
void* sub_000000014008D6F0(void* pDest, const void* pSource);   // 0x000000014008D6F0

struct Object_14008E610 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x000000014008E610
Object_14008E610* sub_000000014008E610(const Object_14008E610* pThis, Object_14008E610* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    sub_000000014008D6F0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_0000000141718C48;
    return pCopy;
}

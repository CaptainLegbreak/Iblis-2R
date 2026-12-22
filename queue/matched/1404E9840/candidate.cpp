extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141737780[];   // 0x0000000141737780
void* String_000000014005D060(void* pDest, const void* pSource);   // 0x000000014005D060

struct Object_1404E9840 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x00000001404E9840
Object_1404E9840* sub_00000001404E9840(const Object_1404E9840* pThis, Object_1404E9840* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    String_000000014005D060(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_0000000141737780;
    return pCopy;
}

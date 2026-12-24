extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164ABB0[];   // 0x000000014164ABB0
void* String_000000014005D040(void* pDest, const void* pSource);   // 0x000000014005D040

struct Object_14049D170 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x000000014049D170
Object_14049D170* sub_000000014049D170(const Object_14049D170* pThis, Object_14049D170* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    String_000000014005D040(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_000000014164ABB0;
    return pCopy;
}

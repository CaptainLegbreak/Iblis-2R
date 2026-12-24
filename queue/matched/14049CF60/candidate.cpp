extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164AC98[];   // 0x000000014164AC98
void* String_000000014005D040(void* pDest, const void* pSource);   // 0x000000014005D040

struct Object_14049CF60 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x000000014049CF60
Object_14049CF60* sub_000000014049CF60(const Object_14049CF60* pThis, Object_14049CF60* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    String_000000014005D040(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_000000014164AC98;
    return pCopy;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE488[];   // 0x00000001417BE488
void* sub_00000001410FE5D0(void* pDest, const void* pSource);   // 0x00000001410FE5D0

struct Object_141102690 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x0000000141102690
Object_141102690* sub_0000000141102690(const Object_141102690* pThis, Object_141102690* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    sub_00000001410FE5D0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_00000001417BE488;
    return pCopy;
}

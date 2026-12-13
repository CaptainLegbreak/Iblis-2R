extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE518[];   // 0x00000001417BE518
void* sub_00000001410FE5D0(void* pDest, const void* pSource);   // 0x00000001410FE5D0

struct Object_1411026F0 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x00000001411026F0
Object_1411026F0* sub_00000001411026F0(const Object_1411026F0* pThis, Object_1411026F0* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    sub_00000001410FE5D0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_00000001417BE518;
    return pCopy;
}

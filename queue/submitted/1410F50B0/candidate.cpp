extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD900[];   // 0x00000001417BD900
void* sub_000000014008D6F0(void* pDest, const void* pSource);   // 0x000000014008D6F0

struct Object_1410F50B0 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x00000001410F50B0
Object_1410F50B0* sub_00000001410F50B0(const Object_1410F50B0* pThis, Object_1410F50B0* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    sub_000000014008D6F0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_00000001417BD900;
    return pCopy;
}

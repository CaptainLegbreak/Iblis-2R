extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D8238[];   // 0x00000001416D8238
void* Record_1410B92B0(void* pDest, const void* pSource);   // 0x00000001410B92B0

struct Object_1410B9150 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x00000001410B9150
Object_1410B9150* sub_00000001410B9150(const Object_1410B9150* pThis, Object_1410B9150* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    Record_1410B92B0(pCopy->aMember, pThis->aMember);
    pCopy->pVtable = g_00000001416D8238;
    return pCopy;
}

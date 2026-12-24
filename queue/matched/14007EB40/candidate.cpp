extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CD70[];   // 0x000000014162CD70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Object_14007EB40 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x000000014007EB40
Object_14007EB40* sub_000000014007EB40(const Object_14007EB40* pThis, Object_14007EB40* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    ((void*)sub_00000001400660D0((unsigned long long*)pCopy->aMember, (const unsigned long long*)pThis->aMember));
    pCopy->pVtable = g_000000014162CD70;
    return pCopy;
}

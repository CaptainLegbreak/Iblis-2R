extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CD10[];   // 0x000000014162CD10
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Object_14007ED90 { void** pVtable; void* pFirst; bool bSecond; void* aMember[1]; };

// 0x000000014007ED90
Object_14007ED90* sub_000000014007ED90(const Object_14007ED90* pThis, Object_14007ED90* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    pCopy->bSecond = pThis->bSecond;
    ((void*)sub_00000001400660D0((unsigned long long*)pCopy->aMember, (const unsigned long long*)pThis->aMember));
    pCopy->pVtable = g_000000014162CD10;
    return pCopy;
}

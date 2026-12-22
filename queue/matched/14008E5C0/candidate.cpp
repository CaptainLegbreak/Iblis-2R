extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718C48[];   // 0x0000000141718C48
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Object_14008E5C0 { void** pVtable; bool bFirst; void* pSecond; char aMember[8]; };

// 0x000000014008E5C0
Object_14008E5C0* sub_000000014008E5C0(const Object_14008E5C0* pThis, Object_14008E5C0* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->bFirst = pThis->bFirst;
    pCopy->pSecond = pThis->pSecond;
    ((void*)sub_000000014006B8F0((unsigned long long*)pCopy->aMember, (const unsigned long long*)pThis->aMember));
    pCopy->pVtable = g_0000000141718C48;
    return pCopy;
}

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9800[];   // 0x00000001417F9800
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Object_141343200 { void** pVtable; void* pFirst; const char* pData; unsigned long long nSize; };

// 0x0000000141343200
Object_141343200* sub_0000000141343200(const Object_141343200* pThis, Object_141343200* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    sub_000000014005CDA0(&pCopy->pData, pThis->pData, pThis->nSize);
    pCopy->pVtable = g_00000001417F9800;
    return pCopy;
}

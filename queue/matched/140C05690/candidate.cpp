extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A5058[];   // 0x00000001416A5058
unsigned long long* Payload_1410B91F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct Object_14107E2D0 { void** pVtable; void* pFirst; char aMember[8]; };

// 0x0000000140C05690
Object_14107E2D0* sub_0000000140C05690(const Object_14107E2D0* pThis, Object_14107E2D0* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    ((void*)Payload_1410B91F0((unsigned long long*)pCopy->aMember, (const unsigned long long*)pThis->aMember));
    pCopy->pVtable = g_00000001416A5058;
    return pCopy;
}

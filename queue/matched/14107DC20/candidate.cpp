extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0D18[];   // 0x00000001416D0D18
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Object_14107DC20 { void** pVtable; void* pFirst; const char* pData; unsigned long long nSize; };

// 0x000000014107DC20
Object_14107DC20* sub_000000014107DC20(const Object_14107DC20* pThis, Object_14107DC20* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    sub_000000014005CDB0((String_1400357E0*)&pCopy->pData, (const char*)pThis->pData, pThis->nSize);
    pCopy->pVtable = g_00000001416D0D18;
    return pCopy;
}

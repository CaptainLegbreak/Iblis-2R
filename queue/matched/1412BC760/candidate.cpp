extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170C240[];   // 0x000000014170C240
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Object_1412BC760 { void** pVtable; void* pFirst; const char* pData; unsigned long long nSize; };

// 0x00000001412BC760
Object_1412BC760* sub_00000001412BC760(const Object_1412BC760* pThis, Object_1412BC760* pCopy)
{
    pCopy->pVtable = g_000000014162B7F8;
    pCopy->pFirst = pThis->pFirst;
    sub_000000014005CDB0((String_1400357E0*)&pCopy->pData, (const char*)pThis->pData, pThis->nSize);
    pCopy->pVtable = g_000000014170C240;
    return pCopy;
}

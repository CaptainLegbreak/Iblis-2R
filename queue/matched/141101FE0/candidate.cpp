extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE388[];   // 0x00000001417BE388
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Object_141101FE0 { void** pVtable; void* pFirst; const char* pData; unsigned long long nSize; };

// 0x0000000141101FE0
Object_141101FE0* sub_0000000141101FE0(const Object_141101FE0* pThis, Object_141101FE0* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pFirst = pThis->pFirst;
    sub_000000014005CDA0((String_140035890*)&pCopy->pData, (const char*)pThis->pData, pThis->nSize);
    pCopy->pVtable = g_00000001417BE388;
    return pCopy;
}

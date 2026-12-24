// Copy-constructs the object into pOut: base vtable, the id, two strings, then the derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3BC8[];   // 0x00000001416A3BC8
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct sub_0000000140BF03D0String
{
    const char* pData;
    unsigned long long nSize;
    char pad10[0x28 - 0x10];
};

struct sub_0000000140BF03D0Obj
{
    void** pVTable;
    int nId;
    sub_0000000140BF03D0String first;
    sub_0000000140BF03D0String second;
};

// 0x0000000140BF03D0
sub_0000000140BF03D0Obj* sub_0000000140BF03D0(const sub_0000000140BF03D0Obj* pThis, sub_0000000140BF03D0Obj* pOut)
{
    pOut->pVTable = g_000000014162B7F8;
    pOut->nId = pThis->nId;
    sub_000000014005CDB0((String_1400357E0*)&pOut->first, (const char*)pThis->first.pData, pThis->first.nSize);
    sub_000000014005CDB0((String_1400357E0*)&pOut->second, (const char*)pThis->second.pData, pThis->second.nSize);
    pOut->pVTable = g_00000001416A3BC8;
    return pOut;
}

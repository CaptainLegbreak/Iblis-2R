// Copy-constructs the object into pOut: base vtable, the id, two strings, then the derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417909A0[];   // 0x00000001417909A0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct sub_0000000140C6B820String
{
    const char* pData;
    unsigned long long nSize;
    char pad10[0x28 - 0x10];
};

struct sub_0000000140C6B820Obj
{
    void** pVTable;
    int nId;
    sub_0000000140C6B820String first;
    sub_0000000140C6B820String second;
};

// 0x0000000140C6B820
sub_0000000140C6B820Obj* sub_0000000140C6B820(const sub_0000000140C6B820Obj* pThis, sub_0000000140C6B820Obj* pOut)
{
    pOut->pVTable = g_0000000141717548;
    pOut->nId = pThis->nId;
    sub_000000014005CDA0((String_140035890*)&pOut->first, (const char*)pThis->first.pData, pThis->first.nSize);
    sub_000000014005CDA0((String_140035890*)&pOut->second, (const char*)pThis->second.pData, pThis->second.nSize);
    pOut->pVTable = g_00000001417909A0;
    return pOut;
}

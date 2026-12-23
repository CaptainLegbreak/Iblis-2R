// The virtual copy of a callable capturing a flag, a string and a pointer: base vtable, flag, the string from its
// data and size, the pointer, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141737B08[];   // 0x0000000141737B08
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Text_00000001404EDF50
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    unsigned char pad10[0x18];
};

struct Callable_00000001404EDF50
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    Text_00000001404EDF50 tText;     // 0x10
    void* pContext;          // 0x38
};

// 0x00000001404EDF50
Callable_00000001404EDF50* sub_00000001404EDF50(const Callable_00000001404EDF50* pThis, Callable_00000001404EDF50* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDA0((String_140035890*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_0000000141737B08;
    return pWhere;
}

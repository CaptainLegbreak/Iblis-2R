// Copy-constructs a named object: each base's vtable in turn, the name, the member at +0x10, then the derived vtable.
extern void* g_0000000141667358[];   // 0x0000000141667358
extern void* g_0000000141726AB8[];   // 0x0000000141726AB8
extern void* g_0000000141727210[];   // 0x0000000141727210

void String_140B46CB0(void* pMember, const void* pOther);   // 0x0000000140B46FA0

struct Named_00000001413B66F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps every store in place
    const char* pName;
    char tMember[8];
};

// 0x00000001413B66F0
Named_00000001413B66F0* sub_00000001413B66F0(Named_00000001413B66F0* pThis, const Named_00000001413B66F0* pOther)
{
    pThis->pVtbl = (void**)((char*)g_0000000141667358);
    pThis->pName = pOther->pName;
    pThis->pVtbl = g_0000000141726AB8;
    String_140B46CB0(pThis->tMember, pOther->tMember);
    pThis->pVtbl = g_0000000141727210;
    return pThis;
}

// Copy-constructs a named object: each base's vtable in turn, the name, the member at +0x10, then the derived vtable.
extern char g_0000000141754148[];   // 0x0000000141754148
extern void* g_0000000141813648[];   // 0x0000000141813648
extern void* g_0000000141813E90[];   // 0x0000000141813E90

void sub_0000000140BC12E0(void* pMember, const void* pOther);   // 0x0000000140BC12E0

struct Named_0000000141444D30
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps every store in place
    const char* pName;
    char tMember[8];
};

// 0x0000000141444D30
Named_0000000141444D30* sub_0000000141444D30(Named_0000000141444D30* pThis, const Named_0000000141444D30* pOther)
{
    pThis->pVtbl = (void**)g_0000000141754148;
    pThis->pName = pOther->pName;
    pThis->pVtbl = g_0000000141813648;
    sub_0000000140BC12E0(pThis->tMember, pOther->tMember);
    pThis->pVtbl = g_0000000141813E90;
    return pThis;
}

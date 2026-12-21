// Copy-constructs an object: root vtable and the name, the base vtable, a copy of the member at +0x10, then the
// derived vtable.
extern void* g_0000000141754148[];   // 0x0000000141754148
// iblis: differs legacy source spelling; ABI-identical to the verified type
extern void* g_0000000141813648[];   // 0x0000000141813648
extern void* g_0000000141814318[];   // 0x0000000141814318

void sub_0000000140BC12E0(void* pMember, const void* pSource);   // 0x0000000140BC12E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct sub_0000000141452890_Object
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps every store in place
    const char* pName;
    char tMember[8];
};

// 0x0000000141452890
sub_0000000141452890_Object* sub_0000000141452890(sub_0000000141452890_Object* pThis, const sub_0000000141452890_Object* pSource)
{
    pThis->pVtbl = g_0000000141754148;
    pThis->pName = pSource->pName;
    pThis->pVtbl = g_0000000141813648;
    sub_0000000140BC12E0(pThis->tMember, pSource->tMember);
    pThis->pVtbl = g_0000000141814318;
    return pThis;
}

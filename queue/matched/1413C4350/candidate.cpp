// Copy-constructs an object: root vtable and the name, the base vtable, a copy of the member at +0x10, then the
// derived vtable.
extern void* g_0000000141667358[];   // 0x0000000141667358
extern void* g_0000000141726AB8[];   // 0x0000000141726AB8
extern void* g_0000000141727798[];   // 0x0000000141727798

void sub_0000000140B46FA0(void* pMember, const void* pSource);   // 0x0000000140B46FA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct sub_00000001413C4350_Object
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps every store in place
    const char* pName;
    char tMember[8];
};

// 0x00000001413C4350
sub_00000001413C4350_Object* sub_00000001413C4350(sub_00000001413C4350_Object* pThis, const sub_00000001413C4350_Object* pSource)
{
    pThis->pVtbl = g_0000000141667358;
    pThis->pName = pSource->pName;
    pThis->pVtbl = g_0000000141726AB8;
    sub_0000000140B46FA0(pThis->tMember, pSource->tMember);
    pThis->pVtbl = g_0000000141727798;
    return pThis;
}

// Constructor of a named algorithm object: the base sets the name to "unknown", then the member is built and the derived vtable set.
extern void* g_0000000141813648[];   // 0x0000000141813648
extern void* g_00000001418136C0[];   // 0x00000001418136C0

void sub_0000000140BC12E0(void* pMember);   // 0x0000000140BC12E0

struct sub_00000001414487B0_Object
{
    void** pVtbl;           // +0x00
    const char* szName;     // +0x08
    char aMember[0x08];     // +0x10
};

// 0x00000001414487B0
sub_00000001414487B0_Object* sub_00000001414487B0(sub_00000001414487B0_Object* pThis)
{
    pThis->szName = "unknown";
    pThis->pVtbl = g_0000000141813648;
    sub_0000000140BC12E0(pThis->aMember);
    pThis->pVtbl = g_00000001418136C0;
    return pThis;
}

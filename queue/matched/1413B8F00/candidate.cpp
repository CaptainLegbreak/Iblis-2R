// Constructs an object named "unknown": base vtable, the member at +0x10, then the derived vtable.
extern void* g_0000000141726AB8[];   // 0x0000000141726AB8
extern void* g_00000001417276F8[];   // 0x00000001417276F8

void String_140B46CB0(void* pMember);   // 0x0000000140B46FA0

struct Named_00000001413B8F00
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    const char* pName;
    char tMember[8];
};

// 0x00000001413B8F00
Named_00000001413B8F00* sub_00000001413B8F00(Named_00000001413B8F00* pThis)
{
    pThis->pName = "unknown";
    pThis->pVtbl = g_0000000141726AB8;
    String_140B46CB0(pThis->tMember);
    pThis->pVtbl = g_00000001417276F8;
    return pThis;
}

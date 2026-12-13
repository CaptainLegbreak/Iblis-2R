// Constructs an object named "unknown": base vtable, the member at +0x10, then the derived vtable.
extern void* g_0000000141813648[];   // 0x0000000141813648
extern void* g_0000000141814390[];   // 0x0000000141814390

void sub_0000000140BC12E0(void* pMember);   // 0x0000000140BC12E0

struct Named_0000000141447540
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    const char* pName;
    char tMember[8];
};

// 0x0000000141447540
Named_0000000141447540* sub_0000000141447540(Named_0000000141447540* pThis)
{
    pThis->pName = "unknown";
    pThis->pVtbl = g_0000000141813648;
    sub_0000000140BC12E0(pThis->tMember);
    pThis->pVtbl = g_0000000141814390;
    return pThis;
}

// Sets the object's vtable, then hands the object to a registry callback.
struct Adapter_140AB5FD0
{
    void* pUnused;                                                                    // 0x00
    void (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, void* pThird, int nValue);                          // 0x08
    void* pContext;                                                                   // 0x10
};

Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
extern void* g_000000014168A150[];   // 0x000000014168A150

struct Object_140ABCD60
{
    void** pVtbl;   // 0x00

    void Init();
};

// 0x0000000140ABCD60
void Object_140ABCD60::Init()
{
    pVtbl = g_000000014168A150;
    Adapter_140AB5FD0* pRegistry = sub_0000000140AB5FD0();
    pRegistry->pfnRegister(pRegistry->pContext, this, nullptr, nullptr, false, nullptr, 0);
}

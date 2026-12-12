// Sets the object's vtable, then hands the object to a registry callback.
struct Registry_140B36D20
{
    void* pUnused;                                                                    // 0x00
    void (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, void* pThird, int nValue);                          // 0x08
    void* pContext;                                                                   // 0x10
};

Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040
extern void* g_0000000141777478[];   // 0x0000000141777478

struct Object_140B36D20
{
    void** pVtbl;   // 0x00

    void Init();
};

// 0x0000000140B36D20
void Object_140B36D20::Init()
{
    pVtbl = g_0000000141777478;
    Registry_140B36D20* pRegistry = sub_0000000140B2F040();
    pRegistry->pfnRegister(pRegistry->pContext, this, nullptr, nullptr, false, nullptr, 0);
}

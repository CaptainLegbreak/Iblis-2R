struct Adapter_140B2F040
{
    void* pUnused00;
    void (*pfnRemove)(void* pContext, void* pObject, void* p3, void* p4, bool b5, void* p6, int n7);
    void* pContext;
};
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
struct Stream_140B54670;
void sub_0000000140B54670(Stream_140B54670* pStream);   // 0x0000000140B54670
extern void* g_000000014177A080[];   // 0x000000014177A080
extern void* g_000000014177A070[];   // 0x000000014177A070
extern void* g_0000000141777478[];   // 0x0000000141777478
struct D2Object140B49750Strc
{
    const void* pVTable;
    char pUnused08[0x38];
    const void* pSecondVTable;
    char pUnused48[0xA0];
    char pMember[0x10];
};

// Destructor: member at +0xE8, base vtable, then unregisters the object from the registry.
// 0x0000000140B49750
void sub_0000000140B49750(D2Object140B49750Strc* pObject)
{
    pObject->pVTable = (const void*)g_000000014177A080;
    pObject->pSecondVTable = (const void*)g_000000014177A070;
    sub_0000000140B54670((Stream_140B54670*)pObject->pMember);
    pObject->pVTable = (const void*)((char*)g_0000000141777478);
    Adapter_140B2F040* pRegistry = sub_0000000140B2F040();
    pRegistry->pfnRemove(pRegistry->pContext, pObject, 0, 0, false, 0, 0);
}

struct Adapter_140AB5FD0
{
    void* pUnused00;
    void (*pfnRemove)(void* pContext, void* pObject, void* p3, void* p4, bool b5, void* p6, int n7);
    void* pContext;
};
Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
struct Stream_140ADA710;
void sub_0000000140ADA710(Stream_140ADA710* pStream);   // 0x0000000140ADA710
extern void* g_000000014168CDB8[];   // 0x000000014168CDB8
extern void* g_000000014168CDE8[];   // 0x000000014168CDE8
extern void* g_000000014168A150[];   // 0x000000014168A150
struct D2Object140ACF7F0Strc
{
    const void* pVTable;
    char pUnused08[0x38];
    const void* pSecondVTable;
    char pUnused48[0xA0];
    char pMember[0x10];
};

// Destructor: member at +0xE8, base vtable, then unregisters the object from the registry.
// 0x0000000140ACF7F0
void sub_0000000140ACF7F0(D2Object140ACF7F0Strc* pObject)
{
    pObject->pVTable = (const void*)g_000000014168CDB8;
    pObject->pSecondVTable = (const void*)g_000000014168CDE8;
    sub_0000000140ADA710((Stream_140ADA710*)pObject->pMember);
    pObject->pVTable = (const void*)((char*)g_000000014168A150);
    Adapter_140AB5FD0* pRegistry = sub_0000000140AB5FD0();
    pRegistry->pfnRemove(pRegistry->pContext, pObject, 0, 0, false, 0, 0);
}

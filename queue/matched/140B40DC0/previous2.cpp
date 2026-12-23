struct Object_140B40DC0
{
    virtual void Slot0(int nArg);
};

typedef void (*Callback_140B40DC0)(void* pContext, Object_140B40DC0* pObject, void* pArg1, void* pArg2, bool bFlag, void* pArg3, int nArg4);

struct Adapter_140B2F0D0
{
    char _pad00[0x08];
    Callback_140B40DC0 pfnNotify;   // 0x08
    void* pContext;                 // 0x10
};

Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0

// 0x0000000140B40DC0
void sub_0000000140B40DC0(Object_140B40DC0* pObject)
{
    pObject->Slot0(0);
    Adapter_140B2F0D0* pHooks = sub_0000000140B2F0D0();
    pHooks->pfnNotify(pHooks->pContext, pObject, nullptr, nullptr, true, nullptr, 0);
}

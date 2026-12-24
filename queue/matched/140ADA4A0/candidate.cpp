struct Adapter_140AB5FD0
{
    void* pUnused;                                                                    // 0x00
    void (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, void* pThird, int nValue);                          // 0x08
    void* pContext;                                                                   // 0x10
};

Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0

struct Slot_140ADA4A0
{
    void* pObject;                          // 0x00
};

struct Owner_140ADA4A0
{
    Slot_140ADA4A0* pFirst;                 // 0x00
    Slot_140ADA4A0* pSecond;                // 0x08
    Slot_140ADA4A0* pThird;                 // 0x10
    bool bActive;                           // 0x18
};

static inline void Register_140ADA4A0(Slot_140ADA4A0* pSlot)
{
    void* pObject = pSlot->pObject;
    Adapter_140AB5FD0* pRegistry = sub_0000000140AB5FD0();
    if (pObject)
        pRegistry->pfnRegister(pRegistry->pContext, pObject, nullptr, nullptr, false, nullptr, 0);
}

// Hands the three slot objects to the registry callback when the owner is active.
// 0x0000000140ADA4A0
void sub_0000000140ADA4A0(Owner_140ADA4A0* pThis)
{
    if (!pThis->bActive)
        return;
    Register_140ADA4A0(pThis->pFirst);
    Register_140ADA4A0(pThis->pSecond);
    Register_140ADA4A0(pThis->pThird);
}

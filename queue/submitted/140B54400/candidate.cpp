struct Registry_140B36D20
{
    void* pUnused;                                                                    // 0x00
    void (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, void* pThird, int nValue);                          // 0x08
    void* pContext;                                                                   // 0x10
};

Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040

struct Slot_140B54400
{
    void* pObject;                          // 0x00
};

struct Owner_140B54400
{
    Slot_140B54400* pFirst;                 // 0x00
    Slot_140B54400* pSecond;                // 0x08
    Slot_140B54400* pThird;                 // 0x10
    bool bActive;                           // 0x18
};

static inline void Register_140B54400(Slot_140B54400* pSlot)
{
    void* pObject = pSlot->pObject;
    Registry_140B36D20* pRegistry = sub_0000000140B2F040();
    if (pObject)
        pRegistry->pfnRegister(pRegistry->pContext, pObject, nullptr, nullptr, false, nullptr, 0);
}

// Hands the three slot objects to the registry callback when the owner is active.
// 0x0000000140B54400
void sub_0000000140B54400(Owner_140B54400* pThis)
{
    if (!pThis->bActive)
        return;
    Register_140B54400(pThis->pFirst);
    Register_140B54400(pThis->pSecond);
    Register_140B54400(pThis->pThird);
}

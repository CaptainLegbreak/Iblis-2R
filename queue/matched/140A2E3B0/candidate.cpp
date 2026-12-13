// Resets the context's state, binds the device's two default targets, and forgets the two current bindings.
struct Context_140A2E3B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Reset(int nMode);
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Bind(int nCount, void** ppTargets);
};
struct Device_140A2E3B0
{
    char unk0x000[0x8C0];
    void* pSecondary;   // 0x8C0
    char unk0x8C8[0x1F8];
    void* pPrimary;   // 0xAC0
};
struct Owner_140A2E3B0
{
    char unk0x00[0x28];
    Device_140A2E3B0* pDevice;   // 0x28
    Context_140A2E3B0* pContext;   // 0x30
    char unk0x38[0xA0];
    void* pFirst;   // 0xD8
    void* pSecond;   // 0xE0
};

// 0x0000000140A2E3B0
void sub_0000000140A2E3B0(Owner_140A2E3B0* pThis)
{
    pThis->pContext->Reset(0);
    void* aTargets[2] = { pThis->pDevice->pPrimary, pThis->pDevice->pSecondary };
    pThis->pContext->Bind(2, aTargets);
    pThis->pFirst = 0;
    pThis->pSecond = 0;
}

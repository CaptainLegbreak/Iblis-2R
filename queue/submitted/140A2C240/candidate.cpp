// Rebinds the device at 0x10 to the target of pSource (slot 10), marks the object dirty, clears the counters at
// 0xA4 and 0xD4, then hands the device the pair of pointers at 0xAC0/0x8C0 of the owner at 0x08 (slot 28, mode 2).

struct Device_0000000140A2C240
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Bind(void* pTarget, int nFlags);                       // slot 10 (0x50)
    virtual void Slot11();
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
    virtual void SetPair(int nMode, void* pPair);                        // slot 28 (0xE0)
};

struct Source_0000000140A2C240
{
    void* p00;
    void* pTarget;                          // 0x08
};

struct Owner_0000000140A2C240
{
    char pad00[0x8C0];
    void* p8C0;                             // 0x8C0
    char pad8C8[0xAC0 - 0x8C8];
    void* pAC0;                             // 0xAC0
};

struct Object_0000000140A2C240
{
    void* pVtbl;                            // 0x00
    Owner_0000000140A2C240* pOwner;         // 0x08
    Device_0000000140A2C240* pDevice;       // 0x10
    char pad18[0x18];
    bool bDirty;                            // 0x30
    char pad31[0xA4 - 0x31];
    int nA4;                                // 0xA4
    char padA8[0xD4 - 0xA8];
    int nD4;                                // 0xD4
};

// 0x0000000140A2C240
void sub_0000000140A2C240(Object_0000000140A2C240* pThis, Source_0000000140A2C240* pSource)
{
    auto& vRef = pThis->pDevice;
    vRef->Bind(pSource->pTarget, 0);
    pThis->bDirty = true;
    pThis->nA4 = 0;
    pThis->nD4 = 0;
    auto& tSub = pThis->pOwner;
    void* aPair[2] = { tSub->pAC0, tSub->p8C0 };
    vRef->SetPair(2, aPair);
}

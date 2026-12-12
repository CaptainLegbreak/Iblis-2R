struct Device_140A168B0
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
    virtual void Slot11();
    virtual void Slot12();
    virtual int Slot13();
};

struct Owner_140A168B0
{
    char _pad000[0x2D8];
    bool bActive;                   // 0x2D8
    char _pad2D9[0x2E0 - 0x2D9];
    Device_140A168B0* pDevice;      // 0x2E0
};

// 0x0000000140A168B0
bool sub_0000000140A168B0(Owner_140A168B0* pOwner)
{
    if (!pOwner->bActive)
    {
        return false;
    }
    pOwner->bActive = pOwner->pDevice->Slot13() != 0;
    return pOwner->bActive;
}

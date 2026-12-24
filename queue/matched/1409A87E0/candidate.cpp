// Looks up the device format for the given slot, asks the device whether the format is supported, and when bit 0 of
// the answer is set, enables it on the device. The first argument's stack slot is reused for the answer.
struct Device_1409A87E0
{
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();  virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36();
    virtual long QuerySupport(unsigned int nFormat, unsigned int* pSupport);
    virtual void Enable(unsigned int nFormat);
};
struct Owner_1409A87E0
{
    char unk0x00[0x28];
    Device_1409A87E0* pDevice;   // 0x28
};
extern const unsigned int g_000000014158E8C0[];   // 0x000000014158E8C0

// 0x00000001409A87E0
void sub_00000001409A87E0(unsigned long long nSupport, Owner_1409A87E0* pOwner, unsigned char nSlot)
{
    if (pOwner->pDevice)
    {
        unsigned int nFormat = g_000000014158E8C0[nSlot];
        if (pOwner->pDevice->QuerySupport(nFormat, (unsigned int*)&nSupport) >= 0 && (nSupport & 1))
            pOwner->pDevice->Enable(nFormat);
    }
}

struct Resource_140A2B9F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Target_140A2B9F0
{
    Resource_140A2B9F0* pResource;      // 0x000
    char pad008[0x68];
    void* pKey70;                       // 0x070
    char pad078[0x30];
    void* pKeyA8;                       // 0x0A8
    char pad0B0[0x28];
    void* pKeyD8;                       // 0x0D8
    char pad0E0[0x08];
    void* pKeyE8;                       // 0x0E8
    char pad0F0[0x20];
};

struct Set_140A2B9F0
{
    char pad000[0xA4];
    unsigned int nTargets;              // 0x0A4
    char pad0A8[0x08];
    Target_140A2B9F0 aTargets[1];       // 0x0B0
};

struct Device_140A2B9F0
{
    char pad000[0x4D8];
    char aIndex4D8[0x400];              // 0x4D8
    char aIndex8D8[0x100];              // 0x8D8
    char aIndex9D8[0x100];              // 0x9D8
};

void sub_0000000140A17350(char* pIndex, void* pKey);   // 0x0000000140A17350
// iblis: differs the last two arguments are never read by the callee, and this caller leaves them unset

// Releases every target's resource, drops the views the device's indexes hold for it, and empties the set.
// 0x0000000140A2B9F0
void sub_0000000140A2B9F0(Device_140A2B9F0* pDevice, Set_140A2B9F0* pSet)
{
    for (unsigned int i = 0; i < pSet->nTargets; ++i)
    {
        Target_140A2B9F0& tTarget = pSet->aTargets[i];
        if (tTarget.pResource)
        {
            tTarget.pResource->Release();
            tTarget.pResource = nullptr;
        }
        sub_0000000140A17350(pDevice->aIndex4D8, tTarget.pKey70);
        sub_0000000140A17350(pDevice->aIndex8D8, tTarget.pKeyA8);
        sub_0000000140A17350(pDevice->aIndex8D8, tTarget.pKeyD8);
        sub_0000000140A17350(pDevice->aIndex9D8, tTarget.pKeyE8);
    }
    pSet->nTargets = 0;
}

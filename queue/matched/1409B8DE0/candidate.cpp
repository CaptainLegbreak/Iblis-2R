struct Resource_1409B8DE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Target_1409B8DE0
{
    Resource_1409B8DE0* pResource;      // 0x000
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

struct Set_1409B8DE0
{
    char pad000[0xA4];
    unsigned int nTargets;              // 0x0A4
    char pad0A8[0x08];
    Target_1409B8DE0 aTargets[1];       // 0x0B0
};

struct Device_1409B8DE0
{
    char pad000[0x4D8];
    char aIndex4D8[0x400];              // 0x4D8
    char aIndex8D8[0x100];              // 0x8D8
    char aIndex9D8[0x100];              // 0x9D8
};

void sub_00000001409A4740(char* pIndex, void* pKey);   // 0x00000001409A4740
// iblis: differs the last two arguments are never read by the callee, and this caller leaves them unset

// Releases every target's resource, drops the views the device's indexes hold for it, and empties the set.
// 0x00000001409B8DE0
void sub_00000001409B8DE0(Device_1409B8DE0* pDevice, Set_1409B8DE0* pSet)
{
    for (unsigned int i = 0; i < pSet->nTargets; ++i)
    {
        Target_1409B8DE0& tTarget = pSet->aTargets[i];
        if (tTarget.pResource)
        {
            tTarget.pResource->Release();
            tTarget.pResource = nullptr;
        }
        sub_00000001409A4740(pDevice->aIndex4D8, tTarget.pKey70);
        sub_00000001409A4740(pDevice->aIndex8D8, tTarget.pKeyA8);
        sub_00000001409A4740(pDevice->aIndex8D8, tTarget.pKeyD8);
        sub_00000001409A4740(pDevice->aIndex9D8, tTarget.pKeyE8);
    }
    pSet->nTargets = 0;
}

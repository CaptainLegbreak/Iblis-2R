// Stores eight values clamped to [0, 5] and, unless the first device has flag 0x10 set, passes them to every device
// through its virtual setter; returns the first non-zero result.

struct Device_140D153E0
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual int SetValues(float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7);   // 0xa0
};

struct DeviceInfo_140D153E0
{
    char pad00[0x48];
    unsigned char nFlags;                   // 0x48
};

struct Owner_140D153E0
{
    char pad000[0x88];
    int nDevices;                           // 0x088
    int pad08C;
    Device_140D153E0* apDevices[0x11];      // 0x090
    int nDirty;                             // 0x118
    char pad11C[0x1a0 - 0x11c];
    float afValues[8];                      // 0x1a0
};

static inline float Clamp(float fValue)
{
    return fValue < 0.0f ? 0.0f : (fValue > 5.0f ? 5.0f : fValue);
}

// 0x0000000140D153E0
int sub_0000000140D153E0(Owner_140D153E0* pThis, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7)
{
    int nResult = 0;
    if (!pThis->apDevices[0])
        return 0x24;
    pThis->afValues[0] = Clamp(f0);
    pThis->afValues[1] = Clamp(f1);
    pThis->afValues[2] = Clamp(f2);
    pThis->afValues[3] = Clamp(f3);
    pThis->afValues[4] = Clamp(f4);
    pThis->afValues[5] = Clamp(f5);
    pThis->afValues[6] = Clamp(f6);
    pThis->afValues[7] = Clamp(f7);
    pThis->nDirty = 1;
    if (reinterpret_cast<DeviceInfo_140D153E0*>(pThis->apDevices[0])->nFlags & 0x10)
        return 0;
    for (int i = 0; i < pThis->nDevices; ++i)
    {
        int nCode = pThis->apDevices[i]->SetValues(pThis->afValues[0], pThis->afValues[1], pThis->afValues[2], pThis->afValues[3],
            pThis->afValues[4], pThis->afValues[5], pThis->afValues[6], pThis->afValues[7]);
        if (!nResult)
            nResult = nCode;
    }
    return nResult;
}

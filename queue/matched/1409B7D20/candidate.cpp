// Asks the device for the sizes of an item described by pSource: builds the device's description (flag bits
// remapped 1->1, 2->4, 4->8, 8->2, the element count, the kind looked up in a table) and returns the three sizes.

extern const int g_000000014158EA88[];   // 0x000000014158EA88

struct Source_1409B7D20
{
    unsigned int nFlags;                    // 0x00
    unsigned char nKind;                    // 0x04
    char _unk0x05[0xF];
    int nCount;                             // 0x14
};

struct DeviceDesc_1409B7D20
{
    int nZero00;                            // 0x00
    unsigned int nFlags;                    // 0x04
    int nCount;                             // 0x08
    int nKind;                              // 0x0C
    unsigned long long nZero10;             // 0x10
};

struct DeviceSizes_1409B7D20
{
    unsigned long long nFirst;              // 0x00
    unsigned long long nSecond;             // 0x08
    unsigned long long nThird;              // 0x10
};

struct Sizes_1409B7D20
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    int nThird;                             // 0x08
};

struct Device_1409B7D20
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62();
    virtual void GetSizes(const DeviceDesc_1409B7D20* pDesc, DeviceSizes_1409B7D20* pSizes);   // slot 63
};

struct Renderer_1409B7D20
{
    char _unk0x00[0x98];
    Device_1409B7D20* pDevice;              // 0x98

    Sizes_1409B7D20 GetSizes(const Source_1409B7D20* pSource);
};

// 0x00000001409B7D20
Sizes_1409B7D20 Renderer_1409B7D20::GetSizes(const Source_1409B7D20* pSource)
{
    unsigned int nFlags = pSource->nFlags & 1;
    if (pSource->nFlags & 2)
        nFlags |= 4;
    if (pSource->nFlags & 4)
        nFlags |= 8;
    if (pSource->nFlags & 8)
        nFlags |= 2;
    DeviceDesc_1409B7D20 tDesc;
    tDesc.nZero10 = 0;
    tDesc.nZero00 = 0;
    tDesc.nFlags = nFlags;
    tDesc.nCount = pSource->nCount;
    tDesc.nKind = g_000000014158EA88[pSource->nKind];
    DeviceSizes_1409B7D20 tSizes;
    pDevice->GetSizes(&tDesc, &tSizes);
    Sizes_1409B7D20 tResult;
    tResult.nFirst = (int)tSizes.nFirst;
    tResult.nSecond = (int)tSizes.nSecond;
    tResult.nThird = (int)tSizes.nThird;
    return tResult;
}

// Field names are guesses; only the offsets and stored values come from the image.
struct Desc_140980240
{
    unsigned char nKind;            // 0x00
    int nFormat;                    // 0x04
    unsigned short nMask;           // 0x08
    unsigned char bFlag;            // 0x0A
    int nUnk0C;                     // 0x0C (left unset)
    int nUnk10;                     // 0x10 (left unset)
    int nUnk14;                     // 0x14
    int nUnk18;                     // 0x18
    int nCountA;                    // 0x1C
    int nCountB;                    // 0x20
    int nCountC;                    // 0x24
    unsigned char bUnk28;           // 0x28
    int aUnk2C[4];                  // 0x2C
    unsigned short nUnk3C;          // 0x3C
    unsigned char bUnk3E;           // 0x3E
};

struct Params_140980240
{
    void* pSource;                  // 0x00
    unsigned short nFlags;          // 0x08
    int aUnk0C[4];                  // 0x0C
    unsigned short nUnk1C;          // 0x1C
};

struct Device_140980240
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual void Create(void* pSource, const Desc_140980240* pDesc);   // 0x50
};

struct Inner_140980240;
void sub_0000000140980860(Inner_140980240* pInner, Device_140980240* pDevice, const Params_140980240* pParams, int nIndex);

struct Owner_140980240
{
    void* pSource;                  // 0x00
    char tInner[1];                 // 0x08
};

// 0x0000000140980240
Owner_140980240* sub_0000000140980240(Owner_140980240* pThis, Device_140980240* pDevice, int nIndex)
{
    void* pSource = pThis->pSource;

    Desc_140980240 tDesc;
    tDesc.nKind = 2;
    tDesc.nFormat = 9;
    tDesc.nMask = 0x1F;
    tDesc.bFlag = 0;
    tDesc.nUnk14 = 0;
    tDesc.nUnk18 = 0;
    tDesc.nCountA = 1;
    tDesc.nCountB = 1;
    tDesc.nCountC = 1;
    tDesc.bUnk28 = 0;
    tDesc.aUnk2C[0] = 0;
    tDesc.aUnk2C[1] = 0;
    tDesc.aUnk2C[2] = 0;
    tDesc.aUnk2C[3] = 0;
    tDesc.nUnk3C = 0;
    tDesc.bUnk3E = 0;
    pDevice->Create(pSource, &tDesc);

    Params_140980240 tParams;
    tParams.pSource = pSource;
    tParams.nFlags = 0x8809;
    tParams.aUnk0C[0] = 0;
    tParams.aUnk0C[1] = 0;
    tParams.aUnk0C[2] = 0;
    tParams.aUnk0C[3] = 0;
    tParams.nUnk1C = 0;
    sub_0000000140980860(reinterpret_cast<Inner_140980240*>(pThis->tInner), pDevice, &tParams, nIndex);
    return pThis;
}

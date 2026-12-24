// Field names are guesses; only the offsets and stored values come from the image.
struct Desc_14090D6A0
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

struct Params_14090D6A0
{
    void* pSource;                  // 0x00
    unsigned short nFlags;          // 0x08
    int aUnk0C[4];                  // 0x0C
    unsigned short nUnk1C;          // 0x1C
};

struct Device_14090D6A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual void Create(void* pSource, const Desc_14090D6A0* pDesc);   // 0x50
};

struct Inner_14090D6A0;
void sub_000000014090DCC0(Inner_14090D6A0* pInner, Device_14090D6A0* pDevice, const Params_14090D6A0* pParams, int nIndex);

struct Owner_14090D6A0
{
    void* pSource;                  // 0x00
    char tInner[1];                 // 0x08
};

// 0x000000014090D6A0
Owner_14090D6A0* sub_000000014090D6A0(Owner_14090D6A0* pThis, Device_14090D6A0* pDevice, int nIndex)
{
    void* pSource = pThis->pSource;

    Desc_14090D6A0 tDesc;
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

    Params_14090D6A0 tParams;
    tParams.pSource = pSource;
    tParams.nFlags = 0x8809;
    tParams.aUnk0C[0] = 0;
    tParams.aUnk0C[1] = 0;
    tParams.aUnk0C[2] = 0;
    tParams.aUnk0C[3] = 0;
    tParams.nUnk1C = 0;
    sub_000000014090DCC0(reinterpret_cast<Inner_14090D6A0*>(pThis->tInner), pDevice, &tParams, nIndex);
    return pThis;
}

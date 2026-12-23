struct Desc_140994D70
{
    int nType;      // 0x00
    int nCount;     // 0x04
    int nA;         // 0x08
    int nB;         // 0x0C
    int nC;         // 0x10
};

struct Context_140994D70
{
    virtual void Slot000();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0A0();
    virtual void Slot0A8();
    virtual void Slot0B0();
    virtual void Slot0B8();
    virtual void Slot0C0();
    virtual void Slot0C8();
    virtual void Slot0D0();
    virtual void Slot0D8();
    virtual void Slot0E0();
    virtual void Slot0E8();
    virtual void Slot0F0();
    virtual void Slot0F8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void Slot1E8();
    virtual void Slot1F0();
    virtual void Slot1F8();
    virtual void Slot200();
    virtual void Slot208();
    virtual void Slot210();
    virtual void Slot218();
    virtual void Slot220();
    virtual void Slot228();
    virtual void Slot230();
    virtual void Fn238(void* pShader);   // 0x238
    virtual void Slot240();
    virtual void Slot248();
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Fn290(void* pBuffer, int nOffset, int nFormat, bool bFlag);   // 0x290
    virtual void Fn298(int nSlot, void* pBuffer, void* pView, unsigned int nStride, unsigned int nSize);   // 0x298
    virtual void Slot2A0();
    virtual void Slot2A8();
    virtual void Slot2B0();
    virtual void Slot2B8();
    virtual void Slot2C0();
    virtual void Slot2C8();
    virtual void Slot2D0();
    virtual void Slot2D8();
    virtual void Slot2E0();
    virtual void Slot2E8();
    virtual void Fn2F0(Desc_140994D70* pDesc);   // 0x2F0
};

struct Device_140994D70
{
    char _unk0x00[0x20];
    Context_140994D70 tContext;   // 0x20
};

struct Counter_1408FDF10
{
    char _unk0x00[0x8];
    Device_140994D70* pDevice;   // 0x08
    int nTotal;                  // 0x10
    unsigned char nMode;         // 0x14
    char _unk0x15[0x7];
    int nCount;                  // 0x1C
};

struct Holder_140994D70
{
    char _unk0x00[0x90];
    Counter_1408FDF10** ppCounter;   // 0x90
};

struct Material_140994D70
{
    char _unk0x00[0xE8];
    unsigned char nMode;   // 0xE8
    char _unk0xE9[0x37];
    void* pShader;         // 0x120
};

struct Owner_140994D70
{
    char _unk0x00[0x1CDC8];
    void* pBuffer;          // 0x1CDC8
    void* pView;            // 0x1CDD0
    unsigned int nSize;     // 0x1CDD8
    char _unk0x1CDDC[0x4];
    void* pIndexBuffer;     // 0x1CDE0
};

Owner_140994D70* sub_000000014085BA30();   // 0x000000014085BA30
void sub_00000001408FDF10(Counter_1408FDF10* pThis, unsigned int nValue);   // 0x00000001408FDF10

// 0x0000000140994D70
void sub_0000000140994D70(void* pUnused, Holder_140994D70* pHolder, Material_140994D70** ppMaterial)
{
    Owner_140994D70* pOwner = sub_000000014085BA30();
    Counter_1408FDF10* pCounter = *pHolder->ppCounter;
    pCounter->pDevice->tContext.Fn290(pOwner->pIndexBuffer, 0, 6, false);
    pCounter->pDevice->tContext.Fn298(0, pOwner->pBuffer, pOwner->pView, 0, pOwner->nSize);
    Material_140994D70* pMaterial = *ppMaterial;
    pCounter->nMode = pMaterial->nMode;
    pCounter->pDevice->tContext.Fn238(pMaterial->pShader);
    Desc_140994D70 tDesc;
    tDesc.nC = 0;
    tDesc.nB = 0;
    tDesc.nA = 0;
    tDesc.nCount = 1;
    tDesc.nType = 3;
    sub_00000001408FDF10(pCounter, 3);
    pCounter->pDevice->tContext.Fn2F0(&tDesc);
}

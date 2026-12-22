// Makes a renderer's fixed objects: four samplers and a view of its constant block, then binds the four samplers. Returns
// whether all of them were made.
struct Result_140996240
{
    char nError;                            // 0x00
    char unk0x01[7];
};
struct SamplerDesc_140996240
{
    unsigned char aFilter[3];               // 0x00
    unsigned char b03;                      // 0x03
    unsigned char aAddress[3];              // 0x04
    unsigned char b07;                      // 0x07
    int n08;                                // 0x08
    unsigned char b0C;                      // 0x0C
    unsigned char nCompare;                 // 0x0D
    float fMinLod;                          // 0x10
    float fMaxLod;                          // 0x14
    float f18;                              // 0x18
    float f1C;                              // 0x1C

    __forceinline void SetFilter(unsigned char n)
    {
        aFilter[0] = n;
        aFilter[1] = n;
        aFilter[2] = n;
    }
    __forceinline void SetAddress(unsigned char n)
    {
        aAddress[1] = n;
        aAddress[2] = n;
        aAddress[0] = n;
    }
};
struct Sampler_140996240;
struct View_140996240;
struct Device_140996240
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual Result_140996240* CreateView(Result_140996240* pResult, const void* pBlock, View_140996240** ppView);   // 0x0E8
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Bind(View_140996240* pView, int n2, int nFirst, int nCount, Sampler_140996240** ppSamplers);   // 0x128
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual void Slot4E();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual Result_140996240* CreateSampler(Result_140996240* pResult, const SamplerDesc_140996240* pDesc, Sampler_140996240** ppSampler);   // 0x2F0
};
struct Source_140996240
{
    char unk0x000[0x428];
    char tBlock[1];                         // 0x428
};
struct Renderer_140996240
{
    char unk0x00[0x10];
    Device_140996240* pDevice;              // 0x10
    Source_140996240* pSource;              // 0x18
    char unk0x20[0x20];
    Sampler_140996240* pPointClamp;         // 0x40
    Sampler_140996240* pLinearWrap;         // 0x48
    Sampler_140996240* pPointMirror;        // 0x50
    Sampler_140996240* pPointWrap;          // 0x58
    View_140996240* pView;                  // 0x60
};

// 0x0000000140996240
bool sub_0000000140996240(Renderer_140996240* p)
{
    Result_140996240 tResult;
    {
        SamplerDesc_140996240 tDesc;
        tDesc.SetFilter(0);
        tDesc.b03 = 0;
        tDesc.n08 = 1;
        tDesc.b0C = 0;
        tDesc.nCompare = 2;
        tDesc.fMinLod = 0.0f;
        tDesc.fMaxLod = 16.0f;
        tDesc.f18 = 0.0f;
        tDesc.f1C = 0.0f;
        tDesc.SetAddress(1);
        if (p->pDevice->CreateSampler(&tResult, &tDesc, &p->pPointClamp)->nError)
            return false;
        tDesc.SetAddress(2);
        if (p->pDevice->CreateSampler(&tResult, &tDesc, &p->pPointMirror)->nError)
            return false;
        tDesc.SetFilter(1);
        tDesc.SetAddress(1);
        if (p->pDevice->CreateSampler(&tResult, &tDesc, &p->pLinearWrap)->nError)
            return false;
        tDesc.SetFilter(0);
        tDesc.SetAddress(1);
        if (p->pDevice->CreateSampler(&tResult, &tDesc, &p->pPointWrap)->nError)
            return false;
    }
    if (p->pDevice->CreateView(&tResult, p->pSource->tBlock, &p->pView)->nError)
        return false;
    {
    Sampler_140996240* apSamplers[5];   // the fifth slot is never filled
    apSamplers[0] = p->pPointClamp;
    apSamplers[1] = p->pLinearWrap;
    apSamplers[2] = p->pPointMirror;
    apSamplers[3] = p->pPointWrap;
    p->pDevice->Bind(p->pView, 0, 0, 4, apSamplers);
    }
    return true;
}

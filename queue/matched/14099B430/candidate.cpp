struct Object_14099B3B0;
void sub_000000014099B3B0(Object_14099B3B0* pThis);   // 0x000000014099B3B0

struct Color_14099B430
{
    float r, g, b, a;
};

// A sampler or blend description passed to the device (0x40 bytes; the words at +0x0C and +0x10 are left unset).
struct StateDesc_14099B430
{
    unsigned char nKind;                    // 0x00
    char pad01[3];
    int nFilter;                            // 0x04
    unsigned char nMask;                    // 0x08
    unsigned char b09;                      // 0x09
    unsigned char bFlag0A;                  // 0x0A
    char pad0B;
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int nAddressU;                          // 0x1C
    int nAddressV;                          // 0x20
    int nAddressW;                          // 0x24
    unsigned char bFlag28;                  // 0x28
    char pad29[3];
    Color_14099B430 tBorder;                // 0x2C
    unsigned short n3C;                     // 0x3C
    unsigned char b3E;                      // 0x3E
    char pad3F;
};

struct Handle_14099B430
{
    void* pNative;                          // 0x00
};

struct IDevice_14099B430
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
    virtual void CreateState(void* pTarget, StateDesc_14099B430* pDesc);
};

struct Context_14099B430
{
    char pad00[0x10];
    IDevice_14099B430* pDevice;             // 0x10
};

struct ISink_14099B430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Submit(void* pFirst, void* pSecond);
};

struct Renderer_14099B430
{
    char pad000[8];
    char aFirst[0x48];                      // 0x08
    char aSecond[0xE0];                     // 0x50
    ISink_14099B430* pSink;                 // 0x130
    char pad138[0x20];
    Handle_14099B430* pState;               // 0x158
};

// Creates the renderer's state from a fixed description, then refreshes it and submits its two blocks.
// 0x000000014099B430
void sub_000000014099B430(Renderer_14099B430* pThis, Context_14099B430* pContext)
{
    StateDesc_14099B430 tDesc;
    tDesc.nKind = 2;
    tDesc.nFilter = 9;
    tDesc.nMask = 0x1F;
    tDesc.b09 = 0;
    tDesc.bFlag0A = 0;
    tDesc.n14 = 0;
    tDesc.n18 = 0;
    tDesc.nAddressU = 1;
    tDesc.nAddressV = 1;
    tDesc.nAddressW = 1;
    tDesc.bFlag28 = 0;
    tDesc.tBorder = {};
    tDesc.n3C = 0;
    tDesc.b3E = 0;
    pContext->pDevice->CreateState(pThis->pState->pNative, &tDesc);
    sub_000000014099B3B0((Object_14099B3B0*)pThis);
    pThis->pSink->Submit(pThis->aFirst, pThis->aSecond);
}

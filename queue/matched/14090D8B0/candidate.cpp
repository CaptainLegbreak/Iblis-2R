struct Color_14090D6A0
{
    float aChannels[4];
    __forceinline Color_14090D6A0() : aChannels() {}
};
struct Size3_14090D6A0
{
    int nWidth;
    int nHeight;
    int nDepth;
};
// What a texture is made of.
struct TextureDesc_14090D6A0
{
    unsigned char nHeap;                    // 0x00
    int nUsage;                             // 0x04
    unsigned char nFormat;                  // 0x08
    bool b09;                               // 0x09
    bool b0A;                               // 0x0A
    int n0C;                                // 0x0C  not set
    int n10;                                // 0x10  not set
    Size3_14090D6A0 tSize;                  // 0x14
    int nSlices;                            // 0x20
    int nMips;                              // 0x24
    unsigned char nSamples;                 // 0x28
    Color_14090D6A0 tClear;                 // 0x2C
    bool b3C;                               // 0x3C
    bool b3D;                               // 0x3D
    bool b3E;                               // 0x3E
    __forceinline TextureDesc_14090D6A0() : nHeap(2), nUsage(9), nFormat(0x1F), b09(false), b0A(false), tSize{ 0, 0, 1 }, nSlices(1), nMips(1), nSamples(0), tClear(), b3C(false), b3D(false), b3E(false) {}
};
struct LayerRange
{
    int nMip;                               // 0x00
    int nMips;                              // 0x04
    int nSlice;                             // 0x08
    int nSlices;                            // 0x0C
};
// Which part of a texture a view shows, and how.
struct ViewDesc_14090DCC0
{
    void* pTexture;                         // 0x00
    unsigned char nKind;                    // 0x08
    unsigned char nFormat;                  // 0x09
    LayerRange tRange;                      // 0x0C
    bool b1C;                               // 0x1C
    bool b1D;                               // 0x1D
    __forceinline ViewDesc_14090DCC0() : pTexture(nullptr), nKind(9), nFormat(0x88), tRange(), b1C(false), b1D(false) {}
};
// What a creating call returns.
struct Status_14090DCC0
{
    bool bFailed;                           // 0x00
    unsigned long long nDetail;             // 0x08
};
struct Texture_14090D6A0;
struct Device_14090D6A0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48();
    virtual void GetDesc(Texture_14090D6A0* pTexture, TextureDesc_14090D6A0* pDesc);   // 0x50
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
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
    virtual void Slot238();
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
    virtual void Slot290();
    virtual void Slot298();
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
    virtual void Slot2F0();
    virtual void Slot2F8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual Status_14090DCC0 CreateTexture(const TextureDesc_14090D6A0* pDesc, bool b, void* pThis);   // 0x360
    virtual void Slot368(); virtual void Slot370();
    virtual Status_14090DCC0 CreateView378(const ViewDesc_14090DCC0* pDesc, void** ppView);   // 0x378
    virtual Status_14090DCC0 CreateView380(const ViewDesc_14090DCC0* pDesc, void** ppView);   // 0x380
    virtual Status_14090DCC0 CreateView388(const ViewDesc_14090DCC0* pDesc, void** ppView);   // 0x388
};
struct View_14090DCC0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    Size3_14090D6A0 tSize;                  // 0x18
    __forceinline View_14090DCC0() : p00(nullptr), p08(nullptr), p10(nullptr) {}
};
template <class T> static inline const T& Max(const T& a, const T& b) { return a > b ? a : b; }
static inline int LevelSize(int n, int nMip) { return Max(n >> nMip, 1); }

// Makes the views asked for of one level of a texture and notes that level's size.
// 0x000000014090DCC0
static __declspec(noinline) void sub_000000014090DCC0(View_14090DCC0* pView, Device_14090D6A0* pDevice, const ViewDesc_14090DCC0* pDesc, int nUsage)
{
    TextureDesc_14090D6A0 tTexture;
    pDevice->GetDesc((Texture_14090D6A0*)pDesc->pTexture, &tTexture);
    Size3_14090D6A0 tSize = tTexture.tSize;
    const int nMip = pDesc->tRange.nMip;
    tSize.nWidth = LevelSize(tSize.nWidth, nMip);
    tSize.nHeight = LevelSize(tSize.nHeight, nMip);
    tSize.nDepth = LevelSize(tSize.nDepth, nMip);
    pView->tSize = Size3_14090D6A0{ tSize.nWidth, tSize.nHeight, tSize.nDepth };
    if (nUsage & 1)
    {
        const Status_14090DCC0 tStatus = pDevice->CreateView378(pDesc, &pView->p08);
        if (tStatus.bFailed)
            return;
    }
    if (nUsage & 4)
    {
        const Status_14090DCC0 tStatus = pDevice->CreateView380(pDesc, &pView->p00);
        if (tStatus.bFailed)
            return;
    }
    if (nUsage & 2)
        pDevice->CreateView388(pDesc, &pView->p10);
}
template <class T> static inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }
static inline void MakeSliceView(View_14090DCC0* pView, Device_14090D6A0* pDevice, Texture_14090D6A0* pTexture, int nSlice, int nUsage)
{
    ViewDesc_14090DCC0 tDesc;
    tDesc.pTexture = pTexture;
    tDesc.tRange.nSlice = nSlice;
    tDesc.tRange.nSlices = 1;
    sub_000000014090DCC0(pView, pDevice, &tDesc, nUsage);
}
struct Element_14090DE90;
struct Vector_14090DE90
{
    Element_14090DE90* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    void PushBack(Element_14090DE90* pValue);   // 0x000000014090DE90
};
struct TextureSet_14090D6A0
{
    Texture_14090D6A0* pTexture;            // 0x00
    View_14090DCC0 tView;                   // 0x08
    Vector_14090DE90 tLevelViews;           // 0x30
    Vector_14090DE90 tSliceViews;           // 0x48
};

// Makes a view of each of the texture's slices, up to the number asked for; a cube has six.
// 0x000000014090D8B0
TextureSet_14090D6A0* sub_000000014090D8B0(TextureSet_14090D6A0* pThis, Device_14090D6A0* pDevice, int nUsage, unsigned int nFirst, unsigned int nCount)
{
    TextureDesc_14090D6A0 tTexture;
    pDevice->GetDesc(pThis->pTexture, &tTexture);
    if (tTexture.nHeap == 6)
        nCount = Min(nCount, 6u);
    else
        nCount = Min(nCount, (unsigned int)tTexture.nSlices);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        View_14090DCC0 tView;
        MakeSliceView(&tView, pDevice, pThis->pTexture, i, nUsage);
        pThis->tSliceViews.PushBack((Element_14090DE90*)&tView);
    }
    return pThis;
}

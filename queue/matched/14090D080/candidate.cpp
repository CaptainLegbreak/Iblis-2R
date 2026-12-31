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
// Which part of a texture a view shows, and how.
struct ViewDesc_14090DCC0
{
    void* pTexture;                         // 0x00
    unsigned char nKind;                    // 0x08
    unsigned char nFormat;                  // 0x09
    int nMip;                               // 0x0C
    int nMips;                              // 0x10
    int nSlice;                             // 0x14
    int nSlices;                            // 0x18
    bool b1C;                               // 0x1C
    bool b1D;                               // 0x1D
    __forceinline ViewDesc_14090DCC0() : pTexture(nullptr), nKind(9), nFormat(0x88), nMip(0), nMips(0), nSlice(0), nSlices(0), b1C(false), b1D(false) {}
};
// What a creating call returns.
struct Status_14090DCC0
{
    bool bFailed;                           // 0x00
    void* pDetail;                          // 0x08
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
    virtual Status_14090DCC0 CreateTexture(const TextureDesc_14090D6A0* pDesc, unsigned char nKind, void* pThis);   // 0x360
    virtual void Slot368(); virtual void Slot370();
    virtual Status_14090DCC0 CreateView378(const ViewDesc_14090DCC0* pDesc, void** ppView);   // 0x378
    virtual Status_14090DCC0 CreateView380(const ViewDesc_14090DCC0* pDesc, void** ppView);   // 0x380
    virtual Status_14090DCC0 CreateView388(const ViewDesc_14090DCC0* pDesc, void** ppView);   // 0x388
};
// The width in pixels of a block of the format.
// 0x00000001409EE480
static __declspec(noinline) int sub_00000001409EE480(unsigned char nFormat)
{
    switch (nFormat)
    {
    case 0x52:
    case 0x53:
    case 0x60:
    case 0x61:
    case 0x6E:
    case 0x6F:
        return 5;
    case 0x54:
    case 0x55:
    case 0x62:
    case 0x63:
    case 0x70:
    case 0x71:
        return 6;
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
        return 10;
    case 0x5D:
    case 0x5E:
    case 0x6B:
    case 0x6C:
    case 0x79:
    case 0x7A:
        return 12;
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x7B:
    case 0x7C:
    case 0x7F:
    case 0x80:
        return 8;
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x5F:
    case 0x6D:
    case 0x7D:
    case 0x7E:
    case 0x81:
    case 0x82:
        return 4;
    default:
        return 1;
    }
}

// The height in pixels of a block of the format.
// 0x00000001409EE540
static __declspec(noinline) int sub_00000001409EE540(unsigned char nFormat)
{
    switch (nFormat)
    {
    case 0x53:
    case 0x54:
    case 0x56:
    case 0x59:
    case 0x61:
    case 0x62:
    case 0x64:
    case 0x67:
    case 0x6F:
    case 0x70:
    case 0x72:
    case 0x75:
        return 5;
    case 0x55:
    case 0x57:
    case 0x5A:
    case 0x63:
    case 0x65:
    case 0x68:
    case 0x71:
    case 0x73:
    case 0x76:
        return 6;
    case 0x58:
    case 0x5B:
    case 0x66:
    case 0x69:
    case 0x74:
    case 0x77:
        return 8;
    case 0x5C:
    case 0x5D:
    case 0x6A:
    case 0x6B:
    case 0x78:
    case 0x79:
        return 10;
    case 0x5E:
    case 0x6C:
    case 0x7A:
        return 12;
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x5F:
    case 0x60:
    case 0x6D:
    case 0x6E:
    case 0x7B:
    case 0x7C:
    case 0x7D:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
        return 4;
    default:
        return 1;
    }
}

extern const int g_000000014158F770[];   // 0x000000014158F770
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0 { unsigned long long aWords[5]; };
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct Target_14090D490 { virtual void Destroy(unsigned int nFlags); };
// A small-buffer callable: bit 0 of its first word marks a heap object.
struct Callback_14090D490
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    unsigned long long aInline[4];          // 0x08

    Callback_14090D490(const Callback_14090D490& tOther) : nValue(1) { sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther); }
    __forceinline ~Callback_14090D490() { Reset(); }
    Target_14090D490* Get()
    {
        if (bHeap)
            return (Target_14090D490*)(nValue & ~1ull);
        return (Target_14090D490*)this;
    }
    __forceinline void Reset()
    {
        Target_14090D490* pTarget = Get();
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline Callback_14090D490& operator=(const Callback_14090D490& tOther)
    {
        if (&tOther != this)
        {
            Reset();
            sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
        }
        return *this;
    }
};
struct Target_14090D9E0;
extern Target_14090D9E0* g_0000000141CFB0A0[256];   // 0x0000000141CFB0A0

static inline unsigned int RowPitch(unsigned char nFormat, unsigned int nWidth)
{
    const unsigned int nBlock = sub_00000001409EE480(nFormat);
    return (nWidth - 1 + nBlock) / nBlock * g_000000014158F770[nFormat];
}
static inline unsigned int ImagePitch(unsigned char nFormat, unsigned int nRowPitch, unsigned int nHeight)
{
    const unsigned int nBlock = sub_00000001409EE540(nFormat);
    return (nHeight - 1 + nBlock) / nBlock * nRowPitch;
}
struct TextureSet_14090D6A0
{
    Texture_14090D6A0* pTexture;            // 0x00
    char aViews[0x58];                      // 0x08
    Size3_14090D6A0 tSize;                  // 0x60
    unsigned char nFormat;                  // 0x6C
    unsigned char nSamples;                 // 0x6D  as a power of two
    int n70;                                // 0x70
    int nMips;                              // 0x74
    int nSlices;                            // 0x78
    Callback_14090D490 tTag;                // 0x80
    unsigned char nKind;                    // 0xA8

    __forceinline unsigned long long Bytes(Size3_14090D6A0 tExtent) const
    {
        const unsigned int nRowPitch = RowPitch(nFormat, tExtent.nWidth);
        const unsigned int nImagePitch = ImagePitch(nFormat, nRowPitch, tExtent.nHeight);
        unsigned long long nBytes = nImagePitch * tSize.nDepth;
        if (nMips > 1)
            nBytes = nBytes * 4 / 3;
        nBytes *= (unsigned long long)(long long)nSlices << nSamples;
        return nBytes;
    }
};

// Creates the texture and notes its measures; adds its memory to the running total and lists it in the first free place of
// the registry. A texture that could not be made is left empty.
// 0x000000014090D490
__declspec(noinline) TextureSet_14090D6A0* sub_000000014090D490(TextureSet_14090D6A0* pThis, Device_14090D6A0* pDevice, const TextureDesc_14090D6A0* pDesc, unsigned char nNewKind, unsigned long long* pTotal, bool bShared, Callback_14090D490 tNewTag)
{
    bool bFailed;
    {
        const Status_14090DCC0 tStatus = pDevice->CreateTexture(pDesc, nNewKind, pThis);
        bFailed = tStatus.bFailed;
    }
    if (!bFailed)
    {
        pThis->nKind = nNewKind;
        pThis->nFormat = pDesc->nFormat;
        pThis->tSize = Size3_14090D6A0{ pDesc->tSize.nWidth, pDesc->tSize.nHeight, pDesc->tSize.nDepth };
        pThis->nSamples = pDesc->nSamples;
        pThis->nMips = pDesc->nMips;
        pThis->nSlices = pDesc->nSlices;
        *pTotal += pThis->Bytes(pThis->tSize);
        unsigned int i = 0;
        for (; i < 256; ++i)
        {
            if (!g_0000000141CFB0A0[i])
                break;
        }
        if (i < 256)
            g_0000000141CFB0A0[i] = (Target_14090D9E0*)pThis;
    }
    else
    {
        pThis->nKind = 15;
        pThis->tSize = Size3_14090D6A0{ 0, 0, 0 };
        pThis->nFormat = 0;
        pThis->nSamples = 0;
        pThis->n70 = -1;
        pThis->nMips = 1;
        pThis->nSlices = 1;
    }
    pThis->tTag = tNewTag;
    return pThis;
}
TextureSet_14090D6A0* sub_000000014090D6A0(TextureSet_14090D6A0* pThis, Device_14090D6A0* pDevice, int nUsage);   // 0x000000014090D6A0
TextureSet_14090D6A0* sub_000000014090D8B0(TextureSet_14090D6A0* pThis, Device_14090D6A0* pDevice, int nUsage, unsigned int nFirst, unsigned int nCount);   // 0x000000014090D8B0
TextureSet_14090D6A0* sub_000000014090D790(TextureSet_14090D6A0* pThis, Device_14090D6A0* pDevice, int nUsage, unsigned int nCount);   // 0x000000014090D790
struct __declspec(align(16)) Clear_14090D1E0 { float aChannels[4]; };
struct Size2_14090D1E0
{
    int nWidth;
    int nHeight;
};
template <class T> static inline const T& Max(const T& a, const T& b) { return a > b ? a : b; }

// Makes a texture with several levels, a view of the whole and one of each level.
// 0x000000014090D080
TextureSet_14090D6A0* sub_000000014090D080(TextureSet_14090D6A0* pThis, Device_14090D6A0* pDevice, Size2_14090D1E0 tSize, int nUsage, int nLevelUsage, unsigned char nKind, unsigned char nFormat, int nMips, unsigned long long* pTotal, const char* szName, Callback_14090D490 tTag, Clear_14090D1E0 tClear)
{
    TextureDesc_14090D6A0 tDesc;
    tDesc.nHeap = 2;
    tDesc.nUsage = nUsage;
    tDesc.nFormat = nFormat;
    const int nWidth = tSize.nWidth, nHeight = tSize.nHeight;
    tDesc.tSize = Size3_14090D6A0{ Max(nWidth, 1), Max(nHeight, 1), 1 };
    tDesc.nSlices = 1;
    tDesc.nMips = nMips;
    *(Clear_14090D1E0*)&tDesc.tClear = tClear;
    sub_000000014090D490(pThis, pDevice, &tDesc, nKind, pTotal, false, tTag);
    sub_000000014090D6A0(pThis, pDevice, nUsage);
    sub_000000014090D790(pThis, pDevice, nLevelUsage, nMips);
    return pThis;
}

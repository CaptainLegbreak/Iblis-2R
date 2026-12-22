union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_14097FC20
{
    virtual void Destroy(bool bFree) = 0;
};

struct Storage_1400781C0
{
    unsigned long long aWords[5];

    Storage_1400781C0(Storage_1400781C0& other);
    ~Storage_1400781C0()
    {
        Callable_14097FC20* pTarget = ((Tagged14005F1C0*)this)->bHeap
            ? (Callable_14097FC20*)(aWords[0] & ~1ULL) : (Callable_14097FC20*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

inline Storage_1400781C0::Storage_1400781C0(Storage_1400781C0& other)
{
    aWords[0] = 1;
    sub_00000001400781C0(this, &other);
}

struct Size_14097FC20
{
    int nWidth;
    int nHeight;
};

struct Color_14097FC20
{
    float a[4];
};

// The clear colour as the caller passes it: a 16-byte aligned vector.
struct __declspec(align(16)) Vector4_14097FC20
{
    float a[4];
};

struct Tag_14097FC20
{
};

// The texture description handed to the creator (type 2: a 2D texture).
struct TextureDesc_14097FC20
{
    unsigned char nType;                    // 0x00
    int nFormat;                            // 0x04
    bool b08;                               // 0x08
    bool b09;                               // 0x09
    bool b0A;                               // 0x0A
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int nWidth;                             // 0x14
    int nHeight;                            // 0x18
    int nDepth;                             // 0x1C
    int nArraySize;                         // 0x20
    int nMipLevels;                         // 0x24
    bool b28;                               // 0x28
    Color_14097FC20 tClear;                 // 0x2C
    bool b3C;                               // 0x3C
    bool b3D;                               // 0x3D
    bool b3E;                               // 0x3E
};

struct Texture_14097FC20;
struct Device_14097FC20;
void sub_0000000140980030(Texture_14097FC20* pTexture, Device_14097FC20* pDevice, const TextureDesc_14097FC20* pDesc, bool bFlag, unsigned long long nUser, Tag_14097FC20 tTag, Storage_1400781C0 tCallback);   // 0x0000000140980030
void sub_0000000140980240(Texture_14097FC20* pTexture, Device_14097FC20* pDevice, int nFormat);   // 0x0000000140980240
void sub_0000000140980330(Texture_14097FC20* pTexture, Device_14097FC20* pDevice, int nUsage, int nMipLevels);   // 0x0000000140980330

// Creates a 2D texture: fills the description (size clamped to at least 1x1) and runs the three setup steps.
// 0x000000014097FC20
Texture_14097FC20* sub_000000014097FC20(Texture_14097FC20* pTexture, Device_14097FC20* pDevice, Size_14097FC20 tSize,
    int nFormat, int nUsage, bool bFlag, bool b08, int nMipLevels, unsigned long long nUser, Tag_14097FC20 tTag,
    Storage_1400781C0 tCallback, Vector4_14097FC20 tClear)
{
    TextureDesc_14097FC20 tDesc;
    tDesc.nType = 2;
    tDesc.nFormat = nFormat;
    tDesc.b08 = b08;
    tDesc.b09 = false;
    tDesc.b0A = false;
    tDesc.nWidth = tSize.nWidth > 1 ? tSize.nWidth : 1;
    tDesc.nHeight = tSize.nHeight > 1 ? tSize.nHeight : 1;
    tDesc.nDepth = 1;
    tDesc.nArraySize = 1;
    tDesc.nMipLevels = nMipLevels;
    tDesc.b28 = false;
    tDesc.tClear = *(const Color_14097FC20*)&tClear;
    tDesc.b3C = false;
    tDesc.b3D = false;
    tDesc.b3E = false;
    sub_0000000140980030(pTexture, pDevice, &tDesc, bFlag, nUser, Tag_14097FC20(), tCallback);
    sub_0000000140980240(pTexture, pDevice, nFormat);
    sub_0000000140980330(pTexture, pDevice, nUsage, nMipLevels);
    return pTexture;
}

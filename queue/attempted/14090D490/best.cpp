// Sets up a texture record from its description: on success fills in its size and format, adds its memory to the
// running total and lists it in the first free registry slot; on failure leaves an empty record. Takes over the
// release callback either way.

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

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


extern const unsigned int g_000000014158F770[];   // 0x000000014158F770

struct Callable_14090D490
{
    virtual void Destroy(bool bFree);
};

struct Function_14090D490 : Storage_14006E5A0
{
    void Reset()
    {
        Callable_14090D490* pTarget = (aWords[0] & 1) ? (Callable_14090D490*)(aWords[0] & ~1ull) : (Callable_14090D490*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Function_14090D490& operator=(Function_14090D490&& tOther)
    {
        if (this != &tOther)
        {
            Reset();
            sub_000000014006E5A0(this, &tOther);
        }
        return *this;
    }
    ~Function_14090D490()
    {
        Reset();
    }
};

struct Size_14090D490
{
    unsigned int nWidth;
    unsigned int nHeight;
    unsigned int nDepth;
};

struct Desc_14090D490
{
    char pad00[8];
    unsigned char nFormat;          // 0x08
    char pad09[0x14 - 0x09];
    Size_14090D490 tSize;           // 0x14
    int nArraySize;                 // 0x20
    int nMipLevels;                 // 0x24
    unsigned char nArrayShift;      // 0x28
};

struct Result_14090D490
{
    bool bFailed;
};

struct Texture_14090D490;

struct Device_14090D490
{
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual Result_14090D490 Create(const Desc_14090D490* pDesc, bool bFlag, Texture_14090D490* pTexture);   // +0x360
};

struct Extent_14090D490
{
    unsigned int nWidth;
    unsigned int nHeight;
};

struct Texture_14090D490
{
    char pad00[0x60];
    Size_14090D490 tSize;           // 0x60
    unsigned char nFormat;          // 0x6C
    unsigned char nArrayShift;      // 0x6D
    char pad6E[2];
    int n70;                        // 0x70
    int nMipLevels;                 // 0x74
    int nArraySize;                 // 0x78
    char pad7C[4];
    Function_14090D490 tRelease;    // 0x80
    unsigned char nState;           // 0xA8
};

extern Texture_14090D490* g_0000000141CFB0A0[256];   // 0x0000000141CFB0A0

// 0x000000014090D490
Texture_14090D490* sub_000000014090D490(Texture_14090D490* pThis, Device_14090D490* pDevice, const Desc_14090D490* pDesc,
    bool bFlag, unsigned long long* pTotal, void* pUnused, Function_14090D490 tRelease)
{
    Result_14090D490 tResult = pDevice->Create(pDesc, bFlag, pThis);
    if (!tResult.bFailed)
    {
        pThis->nState = bFlag;
        pThis->nFormat = pDesc->nFormat;
        Size_14090D490 tSize = pDesc->tSize;
        pThis->tSize = tSize;
        pThis->nArrayShift = pDesc->nArrayShift;
        pThis->nMipLevels = pDesc->nMipLevels;
        pThis->nArraySize = pDesc->nArraySize;

        Extent_14090D490 tExtent = *(Extent_14090D490*)&pThis->tSize;
        unsigned int nBlockWidth = sub_00000001409EE480(pThis->nFormat);
        unsigned int nBlockHeight = sub_00000001409EE540(pThis->nFormat);
        unsigned int nBytes = (tExtent.nHeight + nBlockHeight - 1) / nBlockHeight * ((tExtent.nWidth + nBlockWidth - 1) / nBlockWidth)
            * g_000000014158F770[pThis->nFormat] * pThis->tSize.nDepth;
        unsigned long long nSize = nBytes;
        if (pThis->nMipLevels > 1)
            nSize = (unsigned long long)nBytes * 4 / 3;
        *pTotal += ((long long)pThis->nArraySize << pThis->nArrayShift) * nSize;

        unsigned int i = 0;
        for (; i < 256; ++i)
        {
            if (!g_0000000141CFB0A0[i])
                break;
        }
        if (i < 256)
            g_0000000141CFB0A0[i] = pThis;
    }
    else
    {
        pThis->nState = 0xF;
        pThis->tSize.nWidth = 0;
        pThis->tSize.nHeight = 0;
        pThis->tSize.nDepth = 0;
        pThis->nFormat = 0;
        pThis->nArrayShift = 0;
        pThis->n70 = -1;
        pThis->nMipLevels = 1;
        pThis->nArraySize = 1;
    }
    pThis->tRelease = static_cast<Function_14090D490&&>(tRelease);
    return pThis;
}

extern const unsigned int g_0000000141590210[]; // 0x0000000141590210
extern const unsigned int g_000000014158EB30[]; // 0x000000014158EB30

// The two verified callees, kept in this unit so that the compiler knows which registers they leave alone, as the link did.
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

struct Resource_1409BC690
{
    void* p00;       // 0x00
    void* pResource; // 0x08
};
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef); // 0x00000001409ABE20
// iblis: differs its own unit names the queue and the entry by the fields it uses; the callers here hold them as a tracker and a resource, as 0x1409BB700 does
void sub_00000001409C4B20(void* pContext);                           // 0x00000001409C4B20
// iblis: differs the same record under this unit's own type name

struct Texture_1409C6450
{
    void* pVtable;   // 0x00
    void* pResource; // 0x08
    char aUnknown10[4];
    unsigned int nKind : 4; // 0x14
    unsigned int nFormat : 8;
    unsigned int nUnknown12 : 11;
    unsigned int nLastMip : 4;
    char aUnknown18[0x60 - 0x18];
    Resource_1409BC690* pTracked; // 0x60

    unsigned char GetFormat() const
    {
        return (unsigned char)nFormat;
    }
    unsigned int GetSubresource(unsigned int nSlice, unsigned int nMip) const
    {
        return nSlice * (nLastMip + 1) + nMip;
    }
};
struct Extent_1409C6450
{
    unsigned int nWidth;  // 0x00
    unsigned int nHeight; // 0x04
    unsigned int nDepth;  // 0x08
};
// Where the texels lie in a buffer, and which box of which image they are.
struct CopyRegion_1409C6160
{
    unsigned int nOffset;   // 0x00
    unsigned int nRowPitch; // 0x04
    unsigned int nSlice;    // 0x08
    unsigned int nMip;      // 0x0C
    unsigned int nX;        // 0x10
    unsigned int nY;        // 0x14
    unsigned int nZ;        // 0x18
    Extent_1409C6450 tSize; // 0x1C
};
struct Buffer_1409C6160
{
    void* pVtable;   // 0x00
    void* pResource; // 0x08
    char aUnknown10[0x60 - 0x10];
    Resource_1409BC690* pTracked; // 0x60
};
// A box of texels, and one image of a texture, as Direct3D 12 lays them out.
struct Box_1409C6450
{
    unsigned int left;   // 0x00
    unsigned int top;    // 0x04
    unsigned int front;  // 0x08
    unsigned int right;  // 0x0C
    unsigned int bottom; // 0x10
    unsigned int back;   // 0x14
};
struct CopyLocation_1409C6450
{
    void* pResource; // 0x00
    int nType;       // 0x08
    union {
        unsigned int nSubresource; // 0x10
        struct
        {
            unsigned long long nOffset; // 0x10
            unsigned int nFormat;       // 0x18
            unsigned int nWidth;        // 0x1C
            unsigned int nHeight;       // 0x20
            unsigned int nDepth;        // 0x24
            unsigned int nRowPitch;     // 0x28
        } tFootprint;
    };
};
struct CommandList_1409C6450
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void CopyTextureRegion(const CopyLocation_1409C6450* pTo, unsigned int nX, unsigned int nY, unsigned int nZ,
                                   const CopyLocation_1409C6450* pFrom, const Box_1409C6450* pBox);
};

inline unsigned int AlignUp(unsigned int n, unsigned int nAlign)
{
    return (n + nAlign - 1) & ~(nAlign - 1);
}

// A block-compressed image is copied in whole blocks.
inline void RoundToBlocks(unsigned char nFormat, unsigned int& nWidth, unsigned int& nHeight)
{
    if (g_0000000141590210[nFormat] & 0x10)
    {
        const unsigned int nBlockWidth = sub_00000001409EE480(nFormat);
        const unsigned int nBlockHeight = sub_00000001409EE540(nFormat);
        nWidth = AlignUp(nWidth, nBlockWidth);
        nHeight = AlignUp(nHeight, nBlockHeight);
    }
}

struct Context_1409C5120
{
    char aUnknown00[0x30];
    CommandList_1409C6450* pCommands; // 0x30
    char aUnknown38[0x40 - 0x38];
    void* pPending; // 0x40
    char aUnknown48[0x58 - 0x48];
    void* pTracker; // 0x58

    void Track(Resource_1409BC690* pRef)
    {
        if (pRef && pRef->pResource)
            sub_00000001409ABE20(pTracker, pRef);
    }
    void CopyBufferToTexture(Buffer_1409C6160* pFrom, Texture_1409C6450* pTo, const CopyRegion_1409C6160& tRegion);
};

// Records a copy of a box of texels from a buffer to a texture.
// 0x00000001409C5120
void Context_1409C5120::CopyBufferToTexture(Buffer_1409C6160* pFrom, Texture_1409C6450* pTo, const CopyRegion_1409C6160& tRegion)
{
    if (pPending)
        sub_00000001409C4B20(this);
    const unsigned char nFormat = pTo->GetFormat();
    Extent_1409C6450 tSize = tRegion.tSize;
    RoundToBlocks(nFormat, tSize.nWidth, tSize.nHeight);

    CopyLocation_1409C6450 tSource;
    tSource.pResource = pFrom->pResource;
    tSource.nType = 1;
    tSource.tFootprint.nOffset = tRegion.nOffset;
    tSource.tFootprint.nFormat = g_000000014158EB30[nFormat];
    tSource.tFootprint.nWidth = tSize.nWidth;
    tSource.tFootprint.nHeight = tSize.nHeight;
    tSource.tFootprint.nDepth = tSize.nDepth;
    tSource.tFootprint.nRowPitch = tRegion.nRowPitch;

    CopyLocation_1409C6450 tTarget;
    tTarget.pResource = pTo->pResource;
    tTarget.nType = 0;
    tTarget.nSubresource = pTo->GetSubresource(tRegion.nSlice, tRegion.nMip);

    pCommands->CopyTextureRegion(&tTarget, tRegion.nX, tRegion.nY, tRegion.nZ, &tSource, nullptr);
    Track(pFrom->pTracked);
    Track(pTo->pTracked);
}

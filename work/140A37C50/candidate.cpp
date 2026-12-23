extern const unsigned int g_0000000141671F90[];   // 0x0000000141671F90

// The two verified callees, kept in this unit so that the compiler knows which registers they leave alone, as the link did.
// 0x0000000140A611C0
static __declspec(noinline) int sub_0000000140A611C0(unsigned char nFormat)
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

// 0x0000000140A61280
static __declspec(noinline) int sub_0000000140A61280(unsigned char nFormat)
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


struct Resource_140A2F2A0
{
    void* pVtable;                          // 0x00
    void* pData;                            // 0x08
};
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30
void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810

struct Texture_140A37C50
{
    void* pVtable;                          // 0x00
    void* pResource;                        // 0x08
    char aUnknown10[4];
    unsigned int nKind : 4;                 // 0x14
    unsigned int nFormat : 8;
    unsigned int nUnknown12 : 11;
    unsigned int nLastMip : 4;
    char aUnknown18[0x60 - 0x18];
    Resource_140A2F2A0* pManaged;           // 0x60

    unsigned char GetFormat() const { return (unsigned char)nFormat; }
    unsigned int GetSubresource(unsigned int nSlice, unsigned int nMip) const { return nSlice * (nLastMip + 1) + nMip; }
};
struct Extent_140A37C50
{
    unsigned int nWidth;                    // 0x00
    unsigned int nHeight;                   // 0x04
    unsigned int nDepth;                    // 0x08
};
struct Place_140A37C50
{
    unsigned int nSlice;                    // 0x00
    unsigned int nMip;                      // 0x04
    unsigned int nX;                        // 0x08
    unsigned int nY;                        // 0x0C
    unsigned int nZ;                        // 0x10
};
struct CopyRegion_140A37C50
{
    Place_140A37C50 tFrom;                        // 0x00
    Place_140A37C50 tTo;                          // 0x14
    Extent_140A37C50 tSize;                       // 0x28
};
// A box of texels, and one image of a texture, as Direct3D 12 lays them out.
struct Box_140A37C50
{
    unsigned int left;                      // 0x00
    unsigned int top;                       // 0x04
    unsigned int front;                     // 0x08
    unsigned int right;                     // 0x0C
    unsigned int bottom;                    // 0x10
    unsigned int back;                      // 0x14
};
struct CopyLocation_140A37C50
{
    void* pResource;                        // 0x00
    int nType;                              // 0x08
    union
    {
        unsigned int nSubresource;          // 0x10
        unsigned long long aFootprint[4];
    };
};
struct CommandList_140A37C50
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
    virtual void CopyTextureRegion(const CopyLocation_140A37C50* pTo, unsigned int nX, unsigned int nY, unsigned int nZ, const CopyLocation_140A37C50* pFrom, const Box_140A37C50* pBox);
};

inline unsigned int AlignUp(unsigned int n, unsigned int nAlign) { return (n + nAlign - 1) & ~(nAlign - 1); }

// A block-compressed image is copied in whole blocks.
inline void RoundToBlocks(unsigned char nFormat, unsigned int& nWidth, unsigned int& nHeight)
{
    if (g_0000000141671F90[nFormat] & 0x10)
    {
        const unsigned int nBlockWidth = sub_0000000140A611C0(nFormat);
        const unsigned int nBlockHeight = sub_0000000140A61280(nFormat);
        nWidth = AlignUp(nWidth, nBlockWidth);
        nHeight = AlignUp(nHeight, nBlockHeight);
    }
}

struct Context_140A37C50
{
    char aUnknown00[0x30];
    CommandList_140A37C50* pCommands;             // 0x30
    char aUnknown38[0x40 - 0x38];
    void* pPending;                         // 0x40
    char aUnknown48[0x58 - 0x48];
    void* pTracker;                         // 0x58

    void Track(Texture_140A37C50* pTexture)
    {
        Resource_140A2F2A0* const pRef = pTexture->pManaged;
        if (pRef && pRef->pData)
            sub_0000000140A1EA30(pTracker, pRef);
    }
    void CopyTexture(Texture_140A37C50* pFrom, Texture_140A37C50* pTo, const CopyRegion_140A37C50& tRegion);
};

// Records a copy of a box of texels from one texture to another, and keeps both alive for it.
// 0x0000000140A37C50
void Context_140A37C50::CopyTexture(Texture_140A37C50* pFrom, Texture_140A37C50* pTo, const CopyRegion_140A37C50& tRegion)
{
    if (pPending)
        sub_0000000140A37810((char*)this);
    const unsigned char nFormat = pFrom->GetFormat();
    Extent_140A37C50 tSize = tRegion.tSize;
    RoundToBlocks(nFormat, tSize.nWidth, tSize.nHeight);

    CopyLocation_140A37C50 tSource;
    tSource.pResource = pFrom->pResource;
    tSource.nType = 0;
    tSource.nSubresource = pFrom->GetSubresource(tRegion.tFrom.nSlice, tRegion.tFrom.nMip);

    CopyLocation_140A37C50 tTarget;
    tTarget.pResource = pTo->pResource;
    tTarget.nType = 0;
    tTarget.nSubresource = pTo->GetSubresource(tRegion.tTo.nSlice, tRegion.tTo.nMip);

    Box_140A37C50 tBox;
    tBox.left = tRegion.tFrom.nX;
    tBox.top = tRegion.tFrom.nY;
    tBox.front = tRegion.tFrom.nZ;
    tBox.right = tRegion.tFrom.nX + tSize.nWidth;
    tBox.bottom = tRegion.tFrom.nY + tSize.nHeight;
    tBox.back = tRegion.tFrom.nZ + tSize.nDepth;
    pCommands->CopyTextureRegion(&tTarget, tRegion.tTo.nX, tRegion.tTo.nY, tRegion.tTo.nZ, &tSource, &tBox);
    Track(pFrom);
    Track(pTo);
}
// attempt 2

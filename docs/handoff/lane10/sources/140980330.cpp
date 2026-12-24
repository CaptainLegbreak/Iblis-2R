// A texture description as the device reports it.
struct TextureDesc_140980330
{
    unsigned char nType = 2;                    // 0x00
    int nFormat = 9;                            // 0x04
    unsigned char nUsage = 0x1F;                // 0x08
    unsigned char bFlag09 = 0;                  // 0x09
    unsigned char bFlag0A = 0;                  // 0x0A
    int nUnknown0C;                             // 0x0C (left unset)
    int nUnknown10;                             // 0x10 (left unset)
    int nWidth = 0;                             // 0x14
    int nHeight = 0;                            // 0x18
    int nDepth = 1;                             // 0x1C
    int nLayers = 1;                            // 0x20
    unsigned int nMips = 1;                     // 0x24
    unsigned char bFlag28 = 0;                  // 0x28
    int aZero2C[4] = {};                        // 0x2C
    unsigned short nZero3C = 0;                 // 0x3C
    unsigned char bZero3E = 0;                  // 0x3E
};

struct Resource_140980330;

struct Device_140980330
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
    virtual void Describe(Resource_140980330* pResource, TextureDesc_140980330* pDesc);   // 0x50
};

// Which part of a texture a view shows.
struct Range_140980330
{
    int nMip;                                // 0x00
    int nMips;                               // 0x04
    int nLayer;                              // 0x08
    int nLayers;                             // 0x0C
};
struct Request_140980860
{
    Resource_140980330* pResource;              // 0x00
    unsigned char nKind = 9;                    // 0x08
    unsigned char nFlags = 0x88;                // 0x09
    Range_140980330 tRange = {};                     // 0x0C
    unsigned short nZero1C = 0;                 // 0x1C
};

struct Views_140980860
{
    void* pView00 = nullptr;                    // 0x00
    void* pView08 = nullptr;                    // 0x08
    void* pView10 = nullptr;                    // 0x10
    int aSize[2];                               // 0x18 (left unset)
    int nDepth;                                 // 0x20 (left unset)
};
struct Device_140980860;
void sub_0000000140980860(Views_140980860* pViews, Device_140980860* pDevice, const Request_140980860* pRequest, unsigned int nFlags);   // 0x0000000140980860

struct Element_140980A30;
struct Vector_140980A30
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10

    void PushBack(Element_140980A30* pValue);   // 0x0000000140980A30
};

struct Texture_140980330
{
    Resource_140980330* pResource;              // 0x00
    char a08[0x28];                             // 0x08
    Vector_140980A30 tMips;                     // 0x30

    Texture_140980330* CreateViews(Device_140980330* pDevice, unsigned int nFlags, unsigned int nCount);
};

// Makes the views of the texture's first mips, at most nCount of them.
// 0x0000000140980330
Texture_140980330* Texture_140980330::CreateViews(Device_140980330* pDevice, unsigned int nFlags, unsigned int nCount)
{
    TextureDesc_140980330 tDesc;
    pDevice->Describe(pResource, &tDesc);
    if (tDesc.nMips < nCount)
        nCount = tDesc.nMips;
    for (unsigned int nMip = 0; nMip < nCount; ++nMip)
    {
        Views_140980860 tViews;
        Request_140980860 tRequest;
        tRequest.pResource = pResource;
        tRequest.tRange.nMip = nMip;
        tRequest.tRange.nMips = 1;
        sub_0000000140980860(&tViews, reinterpret_cast<Device_140980860*>(pDevice), &tRequest, nFlags);
        tMips.PushBack(reinterpret_cast<Element_140980A30*>(&tViews));
    }
    return this;
}

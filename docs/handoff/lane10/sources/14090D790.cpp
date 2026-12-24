// A texture description as the device reports it.
struct TextureDesc_14090D790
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

struct Resource_14090D790;

struct Device_14090D790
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
    virtual void Describe(Resource_14090D790* pResource, TextureDesc_14090D790* pDesc);   // 0x50
};

// Which part of a texture a view shows.
struct Range_14090D790
{
    int nMip;                                // 0x00
    int nMips;                               // 0x04
    int nLayer;                              // 0x08
    int nLayers;                             // 0x0C
};
struct Request_14090DCC0
{
    Resource_14090D790* pResource;              // 0x00
    unsigned char nKind = 9;                    // 0x08
    unsigned char nFlags = 0x88;                // 0x09
    Range_14090D790 tRange = {};                     // 0x0C
    unsigned short nZero1C = 0;                 // 0x1C
};

struct Views_14090DCC0
{
    void* pView00 = nullptr;                    // 0x00
    void* pView08 = nullptr;                    // 0x08
    void* pView10 = nullptr;                    // 0x10
    int aSize[2];                               // 0x18 (left unset)
    int nDepth;                                 // 0x20 (left unset)
};
struct Device_14090DCC0;
void sub_000000014090DCC0(Views_14090DCC0* pViews, Device_14090DCC0* pDevice, const Request_14090DCC0* pRequest, unsigned int nFlags);   // 0x000000014090DCC0

struct Element_14090DE90;
struct Vector_14090DE90
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10

    void PushBack(Element_14090DE90* pValue);   // 0x000000014090DE90
};

struct Texture_14090D790
{
    Resource_14090D790* pResource;              // 0x00
    char a08[0x28];                             // 0x08
    Vector_14090DE90 tMips;                     // 0x30

    Texture_14090D790* CreateViews(Device_14090D790* pDevice, unsigned int nFlags, unsigned int nCount);
};

// Makes the views of the texture's first mips, at most nCount of them.
// 0x000000014090D790
Texture_14090D790* Texture_14090D790::CreateViews(Device_14090D790* pDevice, unsigned int nFlags, unsigned int nCount)
{
    TextureDesc_14090D790 tDesc;
    pDevice->Describe(pResource, &tDesc);
    if (tDesc.nMips < nCount)
        nCount = tDesc.nMips;
    for (unsigned int nMip = 0; nMip < nCount; ++nMip)
    {
        Views_14090DCC0 tViews;
        Request_14090DCC0 tRequest;
        tRequest.pResource = pResource;
        tRequest.tRange.nMip = nMip;
        tRequest.tRange.nMips = 1;
        sub_000000014090DCC0(&tViews, reinterpret_cast<Device_14090DCC0*>(pDevice), &tRequest, nFlags);
        tMips.PushBack(reinterpret_cast<Element_14090DE90*>(&tViews));
    }
    return this;
}

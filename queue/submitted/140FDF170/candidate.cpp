// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140F6B630
{
    unsigned int nKind;                     // 0x00
    char pad04[0xC];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140F6B630 g_000000014165B130[];   // 0x000000014165B130

struct Extent_140FDF170
{
    float aSize[2];                         // 0x00
};
struct Image_140FDF170
{
    virtual void Slot0();
    virtual unsigned int GetFormat();
    Extent_140FDF170 tExtent;               // 0x08
};
struct Request_140FDF170
{
    char pad00[0x10];
    unsigned int nKind;                     // 0x10
};
struct Data_140FDF170
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
bool sub_0000000140FDB840(unsigned char* pSlot, unsigned int nParam, unsigned int nOption, Request_140FDF170* pRequest,
                          Data_140FDF170* pData, Extent_140FDF170* pExtent);   // 0x0000000140FDB840
bool sub_0000000140FDC470(Image_140FDF170* pImage, Request_140FDF170* pRequest, Data_140FDF170* pData);   // 0x0000000140FDC470
struct Loader_140FDF170
{
    char pad00[0x18];
    Image_140FDF170* pImage;                // 0x18
    char pad20[0x10];
    unsigned char* pSlots;                  // 0x30
    unsigned int nParam;                    // 0x38
    unsigned int nStride;                   // 0x3C
    unsigned int nFlags;                    // 0x40
    unsigned int nOption;                   // 0x44
};

// Loads data into the image when the request's kind matches the image format's: through the loader's slot when it
// has one, falling back to the image's own loader. False for no image, a kind mismatch or empty data.
// 0x0000000140FDF170
bool sub_0000000140FDF170(Loader_140FDF170* pThis, Request_140FDF170* pRequest, Data_140FDF170* pData)
{
    Image_140FDF170* pImage = pThis->pImage;
    if (!pImage)
        return false;
    if (pRequest->nKind != g_000000014165B130[pImage->GetFormat() + 0x1F].nKind)
        return false;
    if (!pData->pData || !pData->nSize)
        return false;
    if (pThis->pSlots && (pThis->nFlags & 1))
    {
        unsigned int nCount = pThis->nFlags & 1;
        Extent_140FDF170 tExtent = pImage->tExtent;
        if (sub_0000000140FDB840(pThis->pSlots + (nCount - 1) * pThis->nStride, pThis->nParam, pThis->nOption, pRequest, pData, &tExtent))
            return true;
    }
    return sub_0000000140FDC470(pImage, pRequest, pData);
}

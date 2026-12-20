typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

// A packed texture description (three dwords of bit fields).
struct PackedDesc_140A1E950
{
    uint32_t nWidthMinus1 : 16;         // 0x00 bits 0-15
    uint32_t nHeightMinus1 : 16;        //      bits 16-31
    uint32_t nType : 4;                 // 0x04 bits 0-3
    uint32_t nFormat : 8;               //      bits 4-11
    uint32_t nDepthMinus1 : 11;         //      bits 12-22
    uint32_t nMipsMinus1 : 4;           //      bits 23-26
    uint32_t nFlags : 3;                //      bits 27-29
    uint32_t nPad : 2;
    uint32_t nSamples : 5;              // 0x08 bits 0-4
    uint32_t bFlag5 : 1;                //      bit 5
    uint32_t bFlag6 : 1;                //      bit 6
    uint32_t bFlag7 : 1;                //      bit 7
};

#pragma pack(push, 1)
// Nine bytes with only the first two set by the constructor.
struct Extra_140A1E950
{
    uint8_t n0;
    uint8_t n1;
    uint8_t a2[7];
    Extra_140A1E950() : n0(0), n1(0) {}
};
#pragma pack(pop)

enum { TEXTYPE_3D = 8 };
struct Extent_140A1E950
{
    int nWidth;
    int nHeight;
    int nDepth;
};
inline Extent_140A1E950 GetExtent(const PackedDesc_140A1E950* pPacked)
{
    Extent_140A1E950 tExtent;
    tExtent.nWidth = pPacked->nWidthMinus1 + 1;
    tExtent.nHeight = pPacked->nHeightMinus1 + 1;
    tExtent.nDepth = pPacked->nType == TEXTYPE_3D ? pPacked->nDepthMinus1 + 1 : 1;
    return tExtent;
}

struct Desc_140A1E950
{
    uint8_t nType;                      // 0x00
    int nSamples;                       // 0x04
    uint8_t nFormat;                    // 0x08
    Extra_140A1E950 tExtra;             // 0x09
    Extent_140A1E950 tExtent;           // 0x14
    int nArraySize;                     // 0x20
    int nMips;                          // 0x24
    uint8_t nFlags;                     // 0x28
    char unk0x29[0x13];
    bool bFlag5;                        // 0x3C
    bool bFlag6;                        // 0x3D
    bool bFlag7;                        // 0x3E
};

// Unpacks the packed description into pDesc.
// 0x0000000140A1E950
void sub_0000000140A1E950(const PackedDesc_140A1E950* pPacked, Desc_140A1E950* pDesc)
{
    pDesc->nType = pPacked->nType;
    pDesc->nFormat = pPacked->nFormat;
    pDesc->tExtra = Extra_140A1E950();
    pDesc->tExtent = GetExtent(pPacked);
    pDesc->nArraySize = pPacked->nType != TEXTYPE_3D ? pPacked->nDepthMinus1 + 1 : 1;
    pDesc->nMips = pPacked->nMipsMinus1 + 1;
    pDesc->nFlags = pPacked->nFlags;
    pDesc->nSamples = pPacked->nSamples;
    pDesc->bFlag5 = pPacked->bFlag5;
    pDesc->bFlag6 = pPacked->bFlag6;
    pDesc->bFlag7 = pPacked->bFlag7;
}

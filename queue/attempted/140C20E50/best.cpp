#include "D2Assert.h"
#include <string.h>

// Reads a texture's header, either the packed one that starts with 't' or the plain one, and lists where each mip
// level starts (the last entry is the end of the data).
struct Blob_140C20E50
{
    const unsigned char* pData;         // 0x00
    unsigned long long nSize;           // 0x08
};

struct Texture_140C20E50
{
    unsigned char bFailed : 1;          // 0x00
    unsigned char bPacked : 1;
    unsigned char bPending : 1;
    unsigned int nFormat;               // 0x04
    unsigned int nWidth;                // 0x08
    unsigned int nHeight;               // 0x0C
    unsigned int nUnknown10;            // 0x10
    unsigned int nLevels;               // 0x14
    unsigned int nFaces;                // 0x18
    unsigned int aOffsets[33];          // 0x1C
};

#pragma pack(push, 1)
struct PackedHeader_140C20E50
{
    unsigned char nTag;                 // 0x00
    unsigned char nFormat;              // 0x01
    unsigned char nLevels;              // 0x02
    unsigned int nFaces;                // 0x03
    unsigned int nWidth;                // 0x07
    unsigned int nUnknown0B;            // 0x0B
};
#pragma pack(pop)

struct PlainHeader_140C20E50
{
    unsigned int nFormat;               // 0x00
    unsigned int nWidth;                // 0x04
    unsigned int nHeight;               // 0x08
    unsigned int nUnknown0C;            // 0x0C
    unsigned int nLevels;               // 0x10
    unsigned int nFaces;                // 0x14
};

static inline bool ReadPacked_140C20E50(Texture_140C20E50* pTexture, const unsigned char* pData, unsigned long long nSize)
{
    if (!pData || !nSize || nSize < sizeof(PackedHeader_140C20E50))
        return false;
    PackedHeader_140C20E50 tHeader;
    memcpy(&tHeader, pData, sizeof(tHeader));
    unsigned long long nLeft = nSize - sizeof(PackedHeader_140C20E50);
    if (tHeader.nTag != 't')
        return false;
    pTexture->nFormat = tHeader.nFormat;
    pTexture->nHeight = 0;
    pTexture->nWidth = tHeader.nWidth;
    pTexture->nLevels = tHeader.nLevels;
    pTexture->nFaces = tHeader.nFaces;
    unsigned long long nLevels = tHeader.nLevels > 32 ? (unsigned char)32 : tHeader.nLevels;
    if (nLeft < nLevels * sizeof(unsigned int))
        return false;
    memcpy(pTexture->aOffsets, pData + sizeof(PackedHeader_140C20E50), nLevels * sizeof(unsigned int));
    pTexture->aOffsets[nLevels] = (unsigned int)nSize;
    pTexture->bPacked = 1;
    return true;
}

// 0x0000000140C20E50
void sub_0000000140C20E50(Blob_140C20E50** ppBlob, Texture_140C20E50** ppTexture, void* pUnused, bool bPacked)
{
    if (!*ppBlob)
    {
        (*ppTexture)->bFailed = 1;
        return;
    }
    if (bPacked)
    {
        if (!ReadPacked_140C20E50(*ppTexture, (*ppBlob)->pData, (*ppBlob)->nSize))
            (*ppTexture)->bFailed = 1;
        return;
    }
    const unsigned char* pData = (*ppBlob)->pData;
    PlainHeader_140C20E50 tHeader = *(const PlainHeader_140C20E50*)pData;
    (*ppTexture)->nLevels = tHeader.nLevels;
    (*ppTexture)->nFaces = tHeader.nFaces;
    (*ppTexture)->nWidth = tHeader.nWidth;
    (*ppTexture)->nFormat = tHeader.nFormat;
    (*ppTexture)->nHeight = tHeader.nHeight;
    unsigned int aOffsets[0x4000];
    unsigned int nLevels = (*ppTexture)->nLevels;
    unsigned int nOffsets = nLevels * (*ppTexture)->nFaces;
    D2_ASSERT(nOffsets < 0x4000);
    memcpy(aOffsets, pData + sizeof(PlainHeader_140C20E50), nOffsets * sizeof(unsigned int));
    D2_ASSERT(nLevels <= 32);
    for (unsigned int i = 0; i < (*ppTexture)->nLevels; ++i)
        (*ppTexture)->aOffsets[i] = aOffsets[i * (*ppTexture)->nFaces];
    (*ppTexture)->aOffsets[(*ppTexture)->nLevels] = (unsigned int)(*ppBlob)->nSize;
    (*ppTexture)->bPending = 0;
}

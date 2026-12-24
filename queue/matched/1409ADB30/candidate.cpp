extern const unsigned int g_0000000141590210[];   // 0x0000000141590210
extern const unsigned int g_000000014158EB30[];   // 0x000000014158EB30
extern const unsigned int g_000000014158ED50[];   // 0x000000014158ED50
extern const unsigned int g_000000014158E9C0[];   // 0x000000014158E9C0

// The D3D12 resource description as the game lays it out.
struct ResourceDesc_1409ADB30
{
    unsigned int Dimension;                 // 0x00
    unsigned long long Alignment;           // 0x08
    unsigned long long Width;               // 0x10
    unsigned int Height;                    // 0x18
    unsigned short DepthOrArraySize;        // 0x1C
    unsigned short MipLevels;               // 0x1E
    unsigned int Format;                    // 0x20
    unsigned int SampleCount;               // 0x24
    unsigned int SampleQuality;             // 0x28
    unsigned int Layout;                    // 0x2C
    unsigned int Flags;                     // 0x30
};

struct Extra_1409ADB30
{
    unsigned char nFirst;                   // 0x00
    unsigned char nLayout;                  // 0x01
    unsigned char aRest[7];                 // 0x02
};

struct TextureInfo_1409ADB30
{
    unsigned char nType;                    // 0x00
    unsigned int nFlags;                    // 0x04
    unsigned char nFormat;                  // 0x08
    Extra_1409ADB30 tExtra;                 // 0x09
    unsigned int nWidth;                    // 0x14
    unsigned int nHeight;                   // 0x18
    unsigned short nDepth;                  // 0x1C
    char pad1E[2];
    unsigned short nArraySize;              // 0x20
    char pad22[2];
    unsigned short nMipLevels;              // 0x24
    char pad26[2];
    unsigned char nSamplesLog2;             // 0x28
    char pad29[0x13];
    bool bTypedFormat;                      // 0x3C
};

struct Result_1409ADB30
{
    short nCode;                            // 0x00
    int nValue;                             // 0x04

    Result_1409ADB30() : nCode(0), nValue(0) {}
};

// Fills a D3D12 resource description from a texture's description (dimension, size, the array size times six for
// cube maps, format, samples and bind flags) and copies the texture's extra block.
// 0x00000001409ADB30
Result_1409ADB30 sub_00000001409ADB30(ResourceDesc_1409ADB30* pDesc, Extra_1409ADB30* pExtra, const TextureInfo_1409ADB30* pInfo)
{
    switch (pInfo->nType)
    {
    case 0:
    case 1:
        pDesc->Dimension = 2;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        pDesc->Dimension = 3;
        break;
    case 8:
        pDesc->Dimension = 4;
        break;
    }
    pDesc->Alignment = 0;
    pDesc->Width = pInfo->nWidth;
    pDesc->Height = pInfo->nHeight;
    unsigned short nDepth;
    switch (pInfo->nType)
    {
    case 6:
    case 7:
        nDepth = pInfo->nArraySize * 6;
        break;
    case 8:
        nDepth = pInfo->nDepth;
        break;
    default:
        nDepth = pInfo->nArraySize;
        break;
    }
    pDesc->DepthOrArraySize = nDepth;
    pDesc->MipLevels = pInfo->nMipLevels;
    if (!pInfo->bTypedFormat && (!(g_0000000141590210[pInfo->nFormat] & 0x20) || !(pInfo->nFlags & 1)))
        pDesc->Format = g_000000014158EB30[pInfo->nFormat];
    else
        pDesc->Format = g_000000014158ED50[pInfo->nFormat];
    pDesc->SampleCount = 1 << pInfo->nSamplesLog2;
    pDesc->SampleQuality = 0;
    pDesc->Flags = 0;
    if (pInfo->nFlags & 2)
        pDesc->Flags = 4;
    if (pInfo->nFlags & 4)
    {
        if (g_0000000141590210[pInfo->nFormat] & 0x20)
        {
            if ((unsigned char)~pInfo->nFlags & 1)
                pDesc->Flags |= 8;
            pDesc->Flags |= 2;
        }
        else
            pDesc->Flags |= 1;
    }
    *pExtra = pInfo->tExtra;
    pDesc->Layout = g_000000014158E9C0[pInfo->tExtra.nLayout];
    return Result_1409ADB30();
}

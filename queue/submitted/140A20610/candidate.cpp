// Fills a D3D12_RAYTRACING_GEOMETRY_DESC from the engine's geometry record. Kind 0 is triangles (transform, index
// and vertex buffer GPU addresses, index format R16 or R32 when there are indices, mapped vertex format); kind 1 is
// AABBs (count, address, stride). Geometry flags map opaque (1) and no-duplicate-any-hit (2).
extern const unsigned int g_00000001416708E0[];   // 0x00000001416708E0

struct Resource_0000000140A20610
{
    char pad00[0x10];
    unsigned long long nGpuAddress;     // 0x10
};

struct Binding_0000000140A20610
{
    unsigned char nKind;                // 0x00  0 texture, 1 buffer
    unsigned int nFlags;                // 0x04
    Resource_0000000140A20610* pMain;   // 0x08
    unsigned int nMainOffset;           // 0x10
    unsigned int nSize;                 // 0x14
    unsigned int nStride;               // 0x18
    unsigned char nLayout;              // 0x1C
    Resource_0000000140A20610* pAux;    // 0x20
    unsigned int nAuxOffset;            // 0x28
    unsigned int nMips;                 // 0x2C
    bool bCompressed;                   // 0x30
    Resource_0000000140A20610* pExtra;  // 0x38
    unsigned int nExtraOffset;          // 0x40
};

struct BufferDesc_0000000140A20610
{
    unsigned int nKind;                 // 0x00
    unsigned int nFlags;                // 0x04
    unsigned long long nSize;           // 0x08
    unsigned long long nAddress;        // 0x10
    unsigned long long nStride;         // 0x18
};

struct TextureDesc_0000000140A20610
{
    unsigned int nKind;                 // 0x00
    unsigned int nFlags;                // 0x04
    unsigned long long nExtraAddress;   // 0x08
    unsigned int nFormat;               // 0x10
    unsigned int nLayout;               // 0x14
    unsigned int nMips;                 // 0x18
    unsigned int nSize;                 // 0x1C
    unsigned long long nAuxAddress;     // 0x20
    unsigned long long nMainAddress;    // 0x28
    unsigned long long nStride;         // 0x30
};

union Desc_0000000140A20610
{
    BufferDesc_0000000140A20610 tBuffer;
    TextureDesc_0000000140A20610 tTexture;
};

static __forceinline unsigned int ConvertFlags_0000000140A20610(unsigned int nFlags)
{
    unsigned int nResult = nFlags & 1;
    if (nFlags & 2)
        nResult |= 2;
    return nResult;
}

// 0x0000000140A20610
void sub_0000000140A20610(Desc_0000000140A20610* pDesc, const Binding_0000000140A20610* pBinding)
{
    auto& tMain = pBinding->pMain;
    switch (pBinding->nKind)
    {
    case 0:
    {
        Resource_0000000140A20610* pMain = tMain;
        Resource_0000000140A20610* pExtra = pBinding->pExtra;
        Resource_0000000140A20610* pAux = pBinding->pAux;
        pDesc->tTexture.nKind = 0;
        pDesc->tTexture.nFlags = ConvertFlags_0000000140A20610(pBinding->nFlags);
        pDesc->tTexture.nExtraAddress = pExtra ? pExtra->nGpuAddress + pBinding->nExtraOffset : 0;
        pDesc->tTexture.nFormat = pBinding->nMips > 0 ? (!pBinding->bCompressed ? 0x39 : 0x2A) : 0;
        pDesc->tTexture.nLayout = g_00000001416708E0[pBinding->nLayout];
        pDesc->tTexture.nMips = pBinding->nMips;
        pDesc->tTexture.nSize = pBinding->nSize;
        pDesc->tTexture.nAuxAddress = pAux ? pAux->nGpuAddress + pBinding->nAuxOffset : 0;
        pDesc->tTexture.nMainAddress = pMain ? pMain->nGpuAddress + pBinding->nMainOffset : 0;
        pDesc->tTexture.nStride = pBinding->nStride;
        break;
    }
    case 1:
    {
        Resource_0000000140A20610* pMain = tMain;
        pDesc->tBuffer.nKind = 1;
        pDesc->tBuffer.nFlags = ConvertFlags_0000000140A20610(pBinding->nFlags);
        pDesc->tBuffer.nSize = pBinding->nSize;
        pDesc->tBuffer.nStride = pBinding->nStride;
        pDesc->tBuffer.nAddress = pMain->nGpuAddress + pBinding->nMainOffset;
        break;
    }
    }
}

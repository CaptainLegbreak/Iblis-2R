#include <intrin.h>

struct Direction_140C9D480
{
    int aDirections[64];
};
extern const Direction_140C9D480 g_00000001416B2480[];   // 0x00000001416B2480
// iblis: differs the same 256-byte rows, read here as the 64 direction remaps of each row rather than its first count

struct Context_140C9D480
{
    unsigned int nFrame;                    // 0x00
    int unk04;
    unsigned char nFlags;                   // 0x08
    char pad09[3];
    int nMode;                              // 0x0C
    char pad10[0x48];
    unsigned int nDirection;                // 0x58
};

struct Header_140C9D480
{
    char pad00[3];
    unsigned char nDirections;              // 0x03
    unsigned char nFrames;                  // 0x04
    char pad05[3];
    int aOffsets[1];                        // 0x08
};

struct Frame_140C9D480
{
    int nFlip;                              // 0x00
    unsigned int nWidth;                    // 0x04
    unsigned int nHeight;                   // 0x08
    int unk0C;
    int unk10;
    int nSize;                              // 0x14
    int unk18;
    int nPaletteSize;                       // 0x1C
};

inline unsigned int FirstBitOrdinal_140C9D480(unsigned int nMask)
{
    if (!nMask)
        return 0;
    unsigned long nIndex;
    _BitScanForward(&nIndex, nMask);
    return nIndex + 1;
}

inline int MapDirection_140C9D480(const Context_140C9D480* pContext, const Header_140C9D480* pHeader)
{
    unsigned int nMask = pHeader->nDirections - 1;
    unsigned int nDirection = pContext->nDirection;
    return g_00000001416B2480[FirstBitOrdinal_140C9D480(nMask)].aDirections[nDirection];
}

// Finds the current frame of the context's direction in a sprite: maps the direction onto the sprite's direction
// count, then walks the frames of that direction, checking each one. Returns null when anything is out of range.
// 0x0000000140C9D480
Frame_140C9D480* sub_0000000140C9D480(const Context_140C9D480* pContext, const Header_140C9D480* pHeader, char* pData)
{
    if (!pData || !pHeader)
        return nullptr;
    unsigned int nFrame = pContext->nFrame;
    if (nFrame >= pHeader->nFrames)
        return nullptr;
    Frame_140C9D480* pFrame = (Frame_140C9D480*)pData;
    int nDirection;
    if (pContext->nMode == 6 && (pContext->nFlags & 2))
        nDirection = MapDirection_140C9D480(pContext, pHeader);
    else if (pContext->nMode == 2)
        nDirection = 0;
    else if (pContext->nMode == 4)
        nDirection = pContext->nDirection;
    else
        nDirection = MapDirection_140C9D480(pContext, pHeader);
    if (nDirection >= pHeader->nDirections - 1)
        return nullptr;
    int nOffset = pHeader->aOffsets[nDirection];
    if (nOffset < 0)
        return nullptr;
    for (int i = 0; i <= (int)nFrame; ++i)
    {
        pFrame = (Frame_140C9D480*)(pData + nOffset);
        if (pFrame->nFlip != 0 || pFrame->nWidth > 0x100 || pFrame->nHeight > 0x100)
            return nullptr;
        nOffset += 0x23 + pFrame->nSize + pFrame->nPaletteSize;
        if (nOffset < 0)
            return nullptr;
    }
    return pFrame;
}

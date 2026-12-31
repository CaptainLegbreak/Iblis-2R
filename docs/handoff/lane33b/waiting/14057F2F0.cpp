#include <string.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct Array_1400E8220
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390
extern Array_1400E8220 g_0000000141D278F8;   // 0x0000000141D278F8

struct FrameBundle_14057F2F0
{
    void* aCommandLists[16];                // 0x00: one for each frame
    char unk0x80[8];                        // 0x80
};

// The loading thread's frame bundle, held for reading.
struct LockedBundle_14057F2F0
{
    FrameBundle_14057F2F0* pBundle;         // 0x00
    _RTL_SRWLOCK* pLock;                    // 0x08
    bool bLocked;                           // 0x10

    LockedBundle_14057F2F0(void* pContext);
    ~LockedBundle_14057F2F0()
    {
        if (bLocked)
            ReleaseSRWLockShared(pLock);
    }
};
void sub_000000014086BDD0(void* pContext, LockedBundle_14057F2F0* pResult);   // 0x000000014086BDD0
__forceinline LockedBundle_14057F2F0::LockedBundle_14057F2F0(void* pContext) { sub_000000014086BDD0(pContext, this); }

#pragma pack(push, 1)
struct Tile_14057F2F0
{
    char unk0x00[4];
    short nCacheIndex;                      // 0x04
    char unk0x06[0x0C - 0x06];
    const unsigned char* pPacked;           // 0x0C
};
#pragma pack(pop)

struct Sprite_14057F2F0
{
    char unk0x00[0x08];
    int nType;                              // 0x08
    short nIndex;                           // 0x0C
    char unk0x0E[0x28 - 0x0E];
    Tile_14057F2F0* pTile;                  // 0x28
};

struct Prism_14057F2F0
{
    void* pContext;                         // 0x00
    char unk0x08[0x330 - 0x08];
    void* pTileCache;                       // 0x330
};

extern unsigned int g_0000000141C1C7A0;   // 0x0000000141C1C7A0
Sprite_14057F2F0* sub_0000000140589C20(void* pCache, void* pCommandList, void* pFrame, void* pPixels, void* pUnused, unsigned int nWidth, unsigned int nHeight);   // 0x0000000140589C20
void* sub_00000001405897B0(void* pCache, unsigned short nIndex);   // 0x00000001405897B0

// Unpacks a 32 by 32 tile: pairs of a number to skip and a number to copy, and two zeros at the end of a row.
static __forceinline void Unpack_14057F2F0(const unsigned char* pFrom, char* pRow)
{
    int nRows = 32;
    memset(pRow, 0, 32 * 32);
    char* pTo = pRow;
    while (nRows)
    {
        const unsigned char nSkip = *pFrom++;
        unsigned char nCopy = *pFrom++;
        if (nSkip || nCopy)
        {
            pTo += nSkip;
            while (nCopy--)
                *pTo++ = *pFrom++;
        }
        else
        {
            --nRows;
            pRow += 32;
            pTo = pRow;
        }
    }
}

static __forceinline short Upload_14057F2F0(void* pCache, void* pCommandList, void* pFrame, Tile_14057F2F0* pTile, void* pPixels, unsigned int nWidth, unsigned int nHeight)
{
    // The size of the pixels, 0x400, is a parameter that the callee doesn't read and that no caller passes.
    Sprite_14057F2F0* pSprite = sub_0000000140589C20(pCache, pCommandList, pFrame, pPixels, nullptr, nWidth, nHeight);
    pSprite->nType = 3;
    pSprite->pTile = pTile;
    return pSprite->nIndex;
}

// Puts a tile into the tile cache if it isn't there yet, and gives back its cell.
// 0x000000014057F2F0
void* sub_000000014057F2F0(Prism_14057F2F0* pPrism, Tile_14057F2F0* pTile)
{
    if (!pTile->nCacheIndex)
    {
        sub_0000000140121390(&g_0000000141D278F8, 0x1000);
        Unpack_14057F2F0(pTile->pPacked, g_0000000141D278F8.pData);
        LockedBundle_14057F2F0 tBundle(pPrism->pContext);
        void* pList = tBundle.pBundle->aCommandLists[g_0000000141C1C7A0]; void* pPixels = g_0000000141D278F8.pData; FrameBundle_14057F2F0* pB = tBundle.pBundle;
        pTile->nCacheIndex = Upload_14057F2F0(pPrism->pTileCache, pList, &pB->unk0x80, pTile, pPixels, 32, 32);
    }
    return sub_00000001405897B0(pPrism->pTileCache, pTile->nCacheIndex);
}

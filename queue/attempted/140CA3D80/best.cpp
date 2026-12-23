// iblis: tls:exe
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;                  // 0x000000014064AC10
    void Slot1() override;                  // 0x0000000140BB4A70
    void Slot2() override;                  // 0x0000000140BB4AB0
    void Slot3() override;                  // 0x0000000140BB4B20
    void Free(void* pMemory) override;      // 0x0000000140BB4B60
    virtual void Slot5();                   // 0x0000000140BB4BA0
};

extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x140BB4BD0's verified body, which LTCG inlined into the loop over the tiles.
__forceinline IAllocator_415AEB00* GetAllocator_Inlined()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
    return s_pAllocator;
}

#pragma pack(push, 4)
struct D2GlideTileStrc
{
    char unk0x00[0x0A];
    unsigned short nLength;             // 0x0A
    unsigned char* pData;               // 0x0C
};
#pragma pack(pop)

struct Node_0000000140CA3D00;
struct List_0000000140CA3D00;
extern List_0000000140CA3D00 g_0000000141F58EA0;   // 0x0000000141F58EA0
void sub_0000000140CA3C20(List_0000000140CA3D00* pCache, Node_0000000140CA3D00* pEntry);   // 0x0000000140CA3C20

struct D2TileLibraryEntryStrc
{
    char unk0x00[0x50];
    int nBlocks;                        // 0x50
    D2GlideTileStrc* pBlocks;           // 0x58
    char unk0x60[8];
    Node_0000000140CA3D00* pCached;     // 0x68
    char unk0x70[8];
};

struct D2TileLibraryHeaderStrc
{
    int nVersion;                       // 0x000
    unsigned int dwFlags;               // 0x004
    char unk0x008[0x104];
    int nTiles;                         // 0x10C
    D2TileLibraryEntryStrc* pFirst;     // 0x110
};

// Drops the library's tiles from the tile cache.
inline void D2CMPTileCacheFreeProject(D2TileLibraryHeaderStrc* pLibrary)
{
    for (int i = 0; i < pLibrary->nTiles; ++i)
    {
        D2TileLibraryEntryStrc* pBlock = &pLibrary->pFirst[i];
        if (pBlock->pCached)
        {
            sub_0000000140CA3C20(&g_0000000141F58EA0, pBlock->pCached);
            pBlock->pBlocks = nullptr;
            pBlock->pCached = nullptr;
        }
    }
}

// Frees a tile library: in one piece when it was loaded in one, else block by block.
// 0x0000000140CA3D80
void sub_0000000140CA3D80(D2TileLibraryHeaderStrc* pLibrary, int bKeep)
{
    D2CMPTileCacheFreeProject(pLibrary);
    if (pLibrary->dwFlags & 4)
    {
        sub_0000000140BB4BD0()->Free(pLibrary);
        return;
    }
    for (int i = 0; i < pLibrary->nTiles; ++i)
    {
        D2TileLibraryEntryStrc* pBlock = &pLibrary->pFirst[i];
        for (int j = 0; j < pBlock->nBlocks; ++j)
        {
            D2GlideTileStrc* pSub = &pBlock->pBlocks[j];
            if (pSub->pData)
                GetAllocator_Inlined()->Free(pSub->pData);
            pSub->nLength = 0;
            pSub->pData = nullptr;
        }
        if (pBlock->pBlocks)
            GetAllocator_Inlined()->Free(pBlock->pBlocks);
        pBlock->pBlocks = nullptr;
        pBlock->nBlocks = 0;
    }
    sub_0000000140BB4BD0()->Free(pLibrary->pFirst);
    pLibrary->pFirst = nullptr;
    pLibrary->nTiles = 0;
    sub_0000000140BB4BD0()->Free(pLibrary);
}

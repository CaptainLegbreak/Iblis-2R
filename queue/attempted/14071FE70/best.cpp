// Sets up a build job from its description: copies the description's header block and its three index lists into
// one arena block, allocates per-entry scratch, then sizes the per-tile and per-polygon output arrays by counting the
// polygons and their vertices across the listed tiles.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct ArenaEntry_14071E320
{
    char* pData;                            // 0x00
    int nSize;                              // 0x08
    bool bHeap;                             // 0x0C
};

struct Arena_14071E320
{
    char* pBuffer;                          // 0x00
    int nUsed;                              // 0x08
    int nTotal;                             // 0x0C
    int nPeak;                              // 0x10
    int nCapacity;                          // 0x14
    ArenaEntry_14071E320* pEntries;         // 0x18
    int nEntryCount;                        // 0x20
    int nEntryCapacity;                     // 0x24
};
void* sub_000000014071E320(Arena_14071E320* pArena, int nSize);   // 0x000000014071E320

struct Polygon_000000014071FE70
{
    char pad000[0xF6];
    short nVertices;                        // 0xF6
    char pad0F8[0x08];
};

struct Tile_000000014071FE70
{
    char pad00[0x30];
    Polygon_000000014071FE70* pPolygons;    // 0x30
    int nPolygons;                          // 0x38
    char pad3C[0x1C];
};

struct World_000000014071FE70
{
    char pad000[0x88];
    Arena_14071E320 tArena;                 // 0x088
    char pad0B0[0x6B8 - 0xB0];
    Tile_000000014071FE70* pTiles;          // 0x6B8
};

struct Header_000000014071FE70
{
    float aValues[16];                      // 0x00
};

struct Desc_000000014071FE70
{
    Header_000000014071FE70 tHeader;        // 0x00
    World_000000014071FE70* pWorld;         // 0x40
    const int* pFirst;                      // 0x48
    int nFirst;                             // 0x50
    const int* pTiles;                      // 0x58
    int nTiles;                             // 0x60
    const int* pThird;                      // 0x68
    int nThird;                             // 0x70
};

// The per-tile output set inside a job: the tiles it covers and its polygon and vertex arrays.
struct TileSet_000000014071FE70
{
    World_000000014071FE70* pWorld;         // 0x00
    int* pTileIds;                          // 0x08
    int nTileIds;                           // 0x10
    void* pPolygonOut;                      // 0x18
    void* pPolygonExtra;                    // 0x20
    void* pVertexOut;                       // 0x28
    void* pVertexExtra;                     // 0x30
    int nPolygons;                          // 0x38
    int nVertices;                          // 0x3C

    __forceinline void Count(World_000000014071FE70* pTileWorld, int* pIds, int nIds)
    {
        pWorld = pTileWorld;
        pTileIds = pIds;
        nTileIds = nIds;
        nPolygons = 0;
        nVertices = 0;
        for (int i = 0; i < nTileIds; ++i)
        {
            Tile_000000014071FE70* pTile = &pWorld->pTiles[pTileIds[i]];
            nPolygons += pTile->nPolygons;
            Polygon_000000014071FE70* pPolygon = pTile->pPolygons;
            for (int j = 0; j < pTile->nPolygons; ++j, ++pPolygon)
                nVertices += pPolygon->nVertices;
        }
    }
};

struct Job_000000014071FE70
{
    World_000000014071FE70* pWorld;         // 0x00
    TileSet_000000014071FE70 tTiles;        // 0x08
    char pad48[0x08];
    Header_000000014071FE70 tHeader;        // 0x50
    int* pFirst;                            // 0x90
    int* pTiles;                            // 0x98
    int* pThird;                            // 0xA0
    void* pScratchA;                        // 0xA8
    void* pScratchB;                        // 0xB0
    void* pScratchC;                        // 0xB8
    int nFirst;                             // 0xC0
    int nThird;                             // 0xC4
    int nTiles;                             // 0xC8
    char padCC[0x0C];
    bool bReady;                            // 0xD8
};

// 0x000000014071FE70
void sub_000000014071FE70(Job_000000014071FE70* pThis, const Desc_000000014071FE70* pDesc)
{
    World_000000014071FE70* pDescWorld = pDesc->pWorld;
    pThis->pWorld = pDescWorld;
    Arena_14071E320* pArena = &pDescWorld->tArena;
    pThis->tHeader = pDesc->tHeader;
    pThis->nFirst = pDesc->nFirst;
    pThis->nTiles = pDesc->nTiles;
    pThis->nThird = pDesc->nThird;

    pThis->pFirst = (int*)sub_000000014071E320(pArena, (pThis->nThird + pThis->nTiles + pThis->nFirst) * 4);
    pThis->pTiles = pThis->pFirst + pThis->nFirst;
    pThis->pThird = pThis->pTiles + pThis->nTiles;
    memcpy(pThis->pFirst, pDesc->pFirst, pThis->nFirst * sizeof(int));
    memcpy(pThis->pTiles, pDesc->pTiles, pThis->nTiles * sizeof(int));
    memcpy(pThis->pThird, pDesc->pThird, pThis->nThird * sizeof(int));

    pThis->pScratchA = sub_000000014071E320(pArena, pThis->nFirst * 32);
    pThis->pScratchB = sub_000000014071E320(pArena, pThis->nFirst * 32);
    pThis->pScratchC = sub_000000014071E320(pArena, pThis->nFirst * 64);

    pThis->tTiles.Count(pDesc->pWorld, pThis->pTiles, pThis->nTiles);

    pThis->tTiles.pPolygonOut = sub_000000014071E320(pArena, pThis->tTiles.nPolygons * 0x1F0);
    pThis->tTiles.pPolygonExtra = sub_000000014071E320(pArena, pThis->tTiles.nPolygons * 0xB0);
    pThis->tTiles.pVertexOut = sub_000000014071E320(pArena, pThis->tTiles.nVertices * 0x60);
    pThis->tTiles.pVertexExtra = sub_000000014071E320(pArena, pThis->tTiles.nVertices * 0x30);
    pThis->bReady = true;
}

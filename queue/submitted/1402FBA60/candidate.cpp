// DRLGROOMTILE_LoadDT1FilesForRoom (RoomTile.cpp). Shape from Iblis-Codex's 1.14d body (0x0066F240, credit Codex).
// In D2R the data tables are chosen per data version and DATATBLS_GetLevelTypesTxtRecord is inlined across files
// (LTCG), so it is defined inline here; the data directory is a literal ("data\global", propagated at link time).
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2LvlTypesTxt
{
    char szFile[32][60];                    // 0x000
    uint8_t nAct;                           // 0x780
};

struct D2DataTablesStrc
{
    char unk0x00[0x18B0];
    D2LvlTypesTxt* pLvlTypesTxt;            // 0x18B0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x1E0];
    int nLevelType;                         // 0x1E0
};

struct D2TileLibraryHashStrc;

struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    uint32_t dwFlags;                       // 0x50
    char unk0x54[0x80 - 0x54];
    uint32_t dwDT1Mask;                     // 0x80
    char unk0x84[0x90 - 0x84];
    D2DrlgLevelStrc* pLevel;                // 0x90
    char unk0x98[0xB0 - 0x98];
    D2TileLibraryHashStrc* pTiles;          // 0xB0
};

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned __int64 nSize);
int sub_00000001400C9B00(char* szBuffer, const char* szFormat, ...);   // 0x00000001400C9B00
void sub_0000000140CA1920(D2TileLibraryHashStrc** ppTiles, const char* szFile);   // 0x0000000140CA1920
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

inline D2LvlTypesTxt* DATATBLS_GetLevelTypesTxtRecord(uint8_t nVersion, int nLevelType)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return &g_0000000141E14C40[nVersion].pDataTables->pLvlTypesTxt[nLevelType];
}

// 0x00000001402FBA60
void DRLGROOMTILE_LoadDT1FilesForRoom(uint8_t nVersion, D2DrlgRoomStrc* pDrlgRoom)
{
    D2LvlTypesTxt* pLvlTypesTxtRecord = DATATBLS_GetLevelTypesTxtRecord(nVersion, pDrlgRoom->pLevel->nLevelType);

    unsigned int dwDT1Mask = pDrlgRoom->dwDT1Mask;
    for (unsigned int nFileIndex = 0; dwDT1Mask && nFileIndex < 32; dwDT1Mask >>= 1, ++nFileIndex)
    {
        if (dwDT1Mask & 1)
        {
            sub_0000000140CA1920(&pDrlgRoom->pTiles, pLvlTypesTxtRecord->szFile[nFileIndex]);
        }
    }

    char szPath[260] = { 0 };

    sub_00000001400C9B00(szPath, "%s\\Tiles\\Act1\\Outdoors\\Blank.dt1", "data\\global");
    sub_0000000140CA1920(&pDrlgRoom->pTiles, szPath);

    sub_00000001400C9B00(szPath, "%s\\Tiles\\Act1\\Barracks\\InvisWal.dt1", "data\\global");
    sub_0000000140CA1920(&pDrlgRoom->pTiles, szPath);

    sub_00000001400C9B00(szPath, "%s\\Tiles\\Act1\\Barracks\\Warp.dt1", "data\\global");
    sub_0000000140CA1920(&pDrlgRoom->pTiles, szPath);

    pDrlgRoom->dwFlags |= 0x1000000;
}

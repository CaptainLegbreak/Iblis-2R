#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2DrlgOutdoorRoomStrc
{
    char unk0x00[0xA8];
    unsigned int dwFlags;               // 0xA8
    char unk0xAC[4];
    void* pFlagsEx;                     // 0xB0
    char unk0xB8[0x0C];
    int nSubType;                       // 0xC4
    int nSubTheme;                      // 0xC8
    int nSubThemePicked;                // 0xCC
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x30];
    D2SeedStrc pSeed;                   // 0x30
    char unk0x38[8];
    D2DrlgOutdoorRoomStrc* pOutdoor;    // 0x40
    D2DrlgRoomStrc* pDrlgRoomNext;      // 0x48
    unsigned int dwFlags;               // 0x50
    char unk0x54[0x0C];
    D2DrlgCoordStrc pDrlgCoord;         // 0x60
    char unk0x70[0x10];
    unsigned int dwDT1Mask;             // 0x80
};

struct D2DrlgLevelStrc
{
    char unk0x00[8];
    int nRooms;                         // 0x08
    char unk0x0C[4];
    D2DrlgRoomStrc* pFirstRoomEx;       // 0x10
    char unk0x18[0x1E0];
    int nLevelId;                       // 0x1F8
};

struct Record1402A06A0
{
    char unk0x00[0x38];
    int dwSubType;                      // 0x38
    int dwSubTheme;                     // 0x3C
};

struct D2LvlSubTxt
{
    int dwType;                         // 0x00
    char unk0x04[0x44];
    unsigned int dwDt1Mask;             // 0x48
    char unk0x4C[0xD0];
    int nProb[5];                       // 0x11C
    char unk0x130[0x2F0 - 0x130];
};

struct D2DataTablesStrc
{
    char unk0x0[0x1910];
    D2LvlSubTxt* pLvlSubTxt;            // 0x1910
    char unk0x1918[0x10];
    long long* pLvlSubIndex;            // 0x1928
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Registry_14028B4C0
{
    char unk0x00[0xA8];
    char tRooms[0x18];                  // 0xA8
};

D2DrlgRoomStrc* sub_00000001402C98B0(D2DrlgLevelStrc* pLevel, int nType);   // 0x00000001402C98B0
Record1402A06A0* sub_00000001402A06A0(unsigned char nSlot, int nId);   // 0x00000001402A06A0
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
// non-original: noalias, the link knew this append keeps nothing it is given
__declspec(noalias) void sub_00000001402EBC90(void* pRooms, D2DrlgRoomStrc** ppRoom);   // 0x00000001402EBC90

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}

inline D2LvlSubTxt* DATATBLS_GetLvlSubTxtRecord(unsigned char nVersion, int nSubType)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
    D2_ASSERT(nSubType >= 0);
    return &pDataTables->pLvlSubTxt[pDataTables->pLvlSubIndex[nSubType]];
}

inline int DRLGTILESUB_PickSubThemes(unsigned char nVersion, D2DrlgRoomStrc* pDrlgRoom, int nSubType, int nSubTheme)
{
    if (nSubType != -1 && nSubTheme != -1)
    {
        D2LvlSubTxt* pLvlSubTxtRecord = DATATBLS_GetLvlSubTxtRecord(nVersion, nSubType);
        int nMask = 0;
        unsigned int nFlag = 1;
        while (pLvlSubTxtRecord->dwType == nSubType)
        {
            if ((int)(SEED_RollRandomNumber(&pDrlgRoom->pSeed) % 100) < pLvlSubTxtRecord->nProb[nSubTheme])
            {
                nMask |= nFlag;
                pDrlgRoom->dwDT1Mask |= pLvlSubTxtRecord->dwDt1Mask;
            }
            ++pLvlSubTxtRecord;
            nFlag = nFlag << 1 | nFlag >> 31;
        }
        return nMask;
    }
    return 0;
}

inline void DRLGROOM_AddRoomExToLevel(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pDrlgRoom)
{
    pDrlgRoom->pDrlgRoomNext = pLevel->pFirstRoomEx;
    ++pLevel->nRooms;
    pLevel->pFirstRoomEx = pDrlgRoom;
}

// dwRoomFlags is 64 bits wide: the image keeps the registered room in its stack slot, which the compiler reuses only for a value of the same size.
// 0x0000000140300F40
D2DrlgRoomStrc* DRLGOUTPLACE_CreateOutdoorRoomEx(unsigned char nVersion, D2DrlgLevelStrc* pLevel, int nX, int nY, int nWidth, int nHeight, unsigned long long dwRoomFlags, unsigned int dwOutdoorFlags, void* pOutdoorFlagsEx, unsigned int nDT1Mask)
{
    D2DrlgRoomStrc* pRoom = sub_00000001402C98B0(pLevel, 1);
    pRoom->pDrlgCoord.nPosX = nX;
    pRoom->pDrlgCoord.nPosY = nY;
    // Every caller passes 8 by 8: the link folded the size into the body.
    pRoom->pDrlgCoord.nWidth = 8;
    pRoom->pDrlgCoord.nHeight = 8;
    DRLGROOM_AddRoomExToLevel(pLevel, pRoom);

    pRoom->dwFlags |= (unsigned int)dwRoomFlags | 0x80000;

    pRoom->dwDT1Mask = nDT1Mask;
    D2DrlgOutdoorRoomStrc* pOutdoor = pRoom->pOutdoor;
    pOutdoor->dwFlags = dwOutdoorFlags;
    pOutdoor->pFlagsEx = pOutdoorFlagsEx;

    Record1402A06A0* pLevelDef = sub_00000001402A06A0(nVersion, pLevel->nLevelId);
    pOutdoor->nSubType = pLevelDef->dwSubType;
    pOutdoor->nSubTheme = pLevelDef->dwSubTheme;
    pOutdoor->nSubThemePicked = DRLGTILESUB_PickSubThemes(nVersion, pRoom, pLevelDef->dwSubType, pLevelDef->dwSubTheme);

    Registry_14028B4C0* pRegistry = sub_000000014028B4C0();
    D2DrlgRoomStrc* pRegistered = pRoom;
    sub_00000001402EBC90(pRegistry->tRooms, &pRegistered);
    return pRoom;
}

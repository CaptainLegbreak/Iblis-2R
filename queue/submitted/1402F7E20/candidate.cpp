#include "D2Assert.h"

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct Node_1402C9E60;

struct D2DrlgOutdoorInfoStrc
{
    char unk0x000[0x338];
    Node_1402C9E60* pRoomData;          // 0x338
};

struct D2DrlgStrc;

struct D2DrlgLevelStrc
{
    int nDrlgType;                      // 0x00
    char unk0x04[0x14];
    D2DrlgOutdoorInfoStrc* pOutdoors;   // 0x18
    char unk0x20[4];
    D2DrlgCoordStrc pLevelCoords;       // 0x24
    char unk0x34[0x184];
    D2DrlgLevelStrc* pNextLevel;        // 0x1B8
    char unk0x1C0[8];
    D2DrlgStrc* pLevel1C8;              // 0x1C8 drlg
    char unk0x1D0[0x28];
    int nLevelId;                       // 0x1F8
};

struct D2DrlgWarpStrc
{
    int nLevel;                         // 0x00
    int nVis[8];                        // 0x04
    int nWarp[8];                       // 0x24
    D2DrlgWarpStrc* pNext;              // 0x48
};

struct D2DrlgStrc
{
    char unk0x000[0x118];
    D2DrlgWarpStrc* pWarp;              // 0x118
    char unk0x120[0x748];
    D2DrlgLevelStrc* pLevel;            // 0x868
};

struct Record1402A06A0
{
    char unk0x00[0x48];
    int dwVis[8];                       // 0x48
    int dwWarp[8];                      // 0x68
};
Record1402A06A0* sub_00000001402A06A0(unsigned char nSlot, int nId);   // 0x00000001402A06A0

D2DrlgLevelStrc* sub_0000000140258560(unsigned char, D2DrlgStrc*, int); // 0x0000000140258560
// iblis: differs other units give it placeholder types (Item*, Owner*); it allocates the level that DRLG_GetLevel returns, as 0x1402EBAC0 and 0x140304F10 declare it

struct Room_1402C9E60;
void sub_00000001402C9E60(Node_1402C9E60** ppHead, Room_1402C9E60* pRoom, int nKind, int nParam);   // 0x00000001402C9E60

inline D2DrlgLevelStrc* DRLG_GetLevel(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    for (D2DrlgLevelStrc* pLevel = pDrlg->pLevel; pLevel; pLevel = pLevel->pNextLevel)
    {
        if (pLevel->nLevelId == nLevelId)
        {
            return pLevel;
        }
    }
    return sub_0000000140258560(nVersion, pDrlg, nLevelId);
}

inline int* DRLGROOM_GetVisArrayFromLevelId(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    for (D2DrlgWarpStrc* pDrlgWarp = pDrlg->pWarp; pDrlgWarp; pDrlgWarp = pDrlgWarp->pNext)
    {
        D2_ASSERT(pDrlgWarp->nLevel);

        if (nLevelId == pDrlgWarp->nLevel)
        {
            return pDrlgWarp->nVis;
        }
    }

    return sub_00000001402A06A0(nVersion, nLevelId)->dwVis;
}

inline int* DRLGWARP_GetWarpIdArrayFromLevelId(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    for (D2DrlgWarpStrc* pDrlgWarp = pDrlg->pWarp; pDrlgWarp; pDrlgWarp = pDrlgWarp->pNext)
    {
        D2_ASSERT(pDrlgWarp->nLevel);

        if (nLevelId == pDrlgWarp->nLevel)
        {
            return pDrlgWarp->nWarp;
        }
    }

    return sub_00000001402A06A0(nVersion, nLevelId)->dwWarp;
}

inline int DRLG_GetDirectionFromCoordinates(D2DrlgCoordStrc* pDrlgCoord1, D2DrlgCoordStrc* pDrlgCoord2)
{
    if (pDrlgCoord1->nPosX > pDrlgCoord2->nPosX)
    {
        if (pDrlgCoord1->nPosX == pDrlgCoord2->nPosX + pDrlgCoord2->nWidth)
            return 0;
    }
    else
    {
        if (pDrlgCoord2->nPosX == pDrlgCoord1->nPosX + pDrlgCoord1->nWidth)
            return 2;
    }

    if (pDrlgCoord1->nPosY > pDrlgCoord2->nPosY)
    {
        if (pDrlgCoord1->nPosY == pDrlgCoord2->nPosY + pDrlgCoord2->nHeight)
            return 1;
    }
    else
    {
        if (pDrlgCoord2->nPosY == pDrlgCoord1->nPosY + pDrlgCoord1->nHeight)
            return 3;
    }

    return -1;
}

inline void DRLGOUTPLACE_AddOrthToLevel(unsigned char nVersion, D2DrlgLevelStrc* pLevel, int nLevelId)
{
    D2DrlgOutdoorInfoStrc* pOutdoors = pLevel->pOutdoors;
    D2DrlgLevelStrc* pWarpLevel = DRLG_GetLevel(nVersion, pLevel->pLevel1C8, nLevelId);
    const int nDirection = DRLG_GetDirectionFromCoordinates(&pLevel->pLevelCoords, &pWarpLevel->pLevelCoords);
    sub_00000001402C9E60(&pOutdoors->pRoomData, (Room_1402C9E60*)pWarpLevel, nDirection, pWarpLevel->nDrlgType == 2);
}

// 0x00000001402F7E20
void DRLGOUTPLACE_AddLevelOrths(unsigned char nVersion, D2DrlgStrc* pDrlg, int nStartId, int nEndId)
{
    for (int i = nStartId; i <= nEndId; ++i)
    {
        D2DrlgLevelStrc* pLevel = DRLG_GetLevel(nVersion, pDrlg, i);

        if (pLevel->nDrlgType == 3)
        {
            int* pVisArray = DRLGROOM_GetVisArrayFromLevelId(nVersion, pDrlg, i);
            int* pWarpIdArray = DRLGWARP_GetWarpIdArrayFromLevelId(nVersion, pDrlg, i);

            for (int j = 0; j < 8; ++j)
            {
                if (pVisArray[j] && pWarpIdArray[j] == -1)
                {
                    DRLGOUTPLACE_AddOrthToLevel(nVersion, pLevel, pVisArray[j]);
                }
            }
        }
    }
}

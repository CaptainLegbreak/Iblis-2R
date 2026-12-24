#include <iso646.h>
#include <string.h>
struct D2GameStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x000
    int nY;                                 // 0x004
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x000
    int nSubtileY;                          // 0x004
    int nSubtileWidth;                      // 0x008
    int nSubtileHeight;                     // 0x00C
};
struct D2ActiveRoomStrc
{
    char p000[0x80];
    D2DrlgCoordsStrc tCoords;               // 0x080
};
struct D2BoundingBoxStrc
{
    int nLeft;                              // 0x000
    int nBottom;                            // 0x004
    int nRight;                             // 0x008
    int nTop;                               // 0x00C
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc* pRoom, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x00000001402AB2B0

inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (pRoom)
        *pCoords = pRoom->tCoords;
    else
        *pCoords = {};
}

inline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nSizeX, unsigned int nSizeY, int nMask)
{
    if ((int)nSizeX <= 1 && (int)nSizeY <= 1)
        return sub_00000001402AB0A0(pRoom, nX, nY, nMask);
    D2BoundingBoxStrc tBox;
    tBox.nLeft = nX - (nSizeX >> 1);
    tBox.nBottom = nY - (nSizeY >> 1);
    tBox.nRight = tBox.nLeft + nSizeX - 1;
    tBox.nTop = tBox.nBottom + nSizeY - 1;
    return sub_00000001402AB2B0(pRoom, &tBox, nMask);
}

// 0x000000014036AF70
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom, int nRadius, int nUnused)
{
    D2CoordStrc tCenter;
    tCenter.nX = pCoord->nX - (nSize >> 1);
    tCenter.nY = pCoord->nY - (nSize >> 1);
    D2CoordStrc tPos;
    tPos.nX = tCenter.nX;
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    for (int j = 1; j < 100; ++j)
    {
        const int i = -j;
        for (int y = j; y > i; y -= 2)
        {
            tPos.nY = y + tCenter.nY;
            D2ActiveRoomStrc* pRoom1 = pRoom;
            if (tPos.nY < tCoords.nSubtileY or tPos.nY >= tCoords.nSubtileY + tCoords.nSubtileHeight)
                pRoom1 = COLLISION_GetRoomBySubTileCoordinates(pRoom, tPos.nX, tPos.nY);
            if (pRoom1)
            {
                for (int x = i; x < j; x += 2)
                {
                    D2ActiveRoomStrc* pRoom2 = pRoom1;
                    DUNGEON_GetRoomCoordinates(pRoom2, &tCoords);
                    tPos.nX = x + tCenter.nX;
                    if (tPos.nX < tCoords.nSubtileX or tPos.nY >= tCoords.nSubtileX + tCoords.nSubtileWidth)
                        pRoom2 = COLLISION_GetRoomBySubTileCoordinates(pRoom1, tPos.nX, tPos.nY);
                    if (pRoom2 && !COLLISION_CheckMaskWithSizeXY(pRoom2, tPos.nX, tPos.nY, 2 * nSize + 1, 2 * nSize + 1, nMask)
                        && (unsigned int)tPos.nX >= (unsigned int)tCoords.nSubtileX && (unsigned int)tPos.nX < (unsigned int)(tCoords.nSubtileX + tCoords.nSubtileWidth)
                        && (unsigned int)tPos.nY >= (unsigned int)tCoords.nSubtileY && (unsigned int)tPos.nY < (unsigned int)(tCoords.nSubtileY + tCoords.nSubtileHeight))
                    {
                        pCoord->nX = (nSize >> 1) + tPos.nX;
                        pCoord->nY = (nSize >> 1) + tPos.nY;
                        *ppFreeRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom2, pCoord->nX, pCoord->nY);
                        return;
                    }
                }
            }
        }
    }
    *ppFreeRoom = nullptr;
}

#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX, nTileY, nTileWidth, nTileHeight;
};
struct D2BoundingBoxStrc
{
    int nLeft;                              // 0x00
    int nBottom;                            // 0x04
    int nRight;                             // 0x08
    int nTop;                               // 0x0C
    D2BoundingBoxStrc(int x, int y, unsigned int sx, unsigned int sy)
    {
        nLeft = x - sx / 2;
        nRight = nLeft + sx - 1;
        nBottom = y - sy / 2;
        nTop = nBottom + sy - 1;
    }
};
struct D2ActiveRoomStrc
{
    char p00[0x80];
    D2DrlgCoordsStrc coords;                // 0x80
};
unsigned short sub_0000000140263540(D2ActiveRoomStrc* pRoom, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x0000000140263540
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
inline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int x, int y, int sx, int sy, unsigned short nMask)
{
    if (sx <= 1 && sy <= 1)
        return sub_0000000140263330(pRoom, x, y, nMask);
    D2BoundingBoxStrc tBox(x, y, sx, sy);
    return sub_0000000140263540(pRoom, &tBox, nMask);
}
// Whether an object of the given size can stand at a point: the room has to be two subtiles wide and high, the point has
// to keep more than two from its near edges and the object's size from the far ones, and nothing may stand in the way.
// 0x0000000140325020
int sub_0000000140325020(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords, D2CoordStrc* pPoint, int nSizeX, int nSizeY)
{
    D2_ASSERT(pCoords);
    if (pCoords->nSubtileWidth < 2 || pCoords->nSubtileHeight < 2)
        return 0;
    if ((unsigned short)pPoint->nX <= pCoords->nSubtileX + 2 || (unsigned short)pPoint->nY <= pCoords->nSubtileY + 2 || (unsigned short)pPoint->nX >= pCoords->nSubtileX - nSizeX + pCoords->nSubtileWidth || (unsigned short)pPoint->nY >= pCoords->nSubtileY - nSizeY + pCoords->nSubtileHeight)
        return 0;
    const unsigned short nMask = COLLISION_CheckMaskWithSizeXY(pRoom, pPoint->nX, pPoint->nY, nSizeX + 2, nSizeY + 2, 0x3F11);
    if (nMask)
        return 0;
    return 1;
}

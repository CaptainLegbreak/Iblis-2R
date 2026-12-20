#include "D2Assert.h"

struct Room_1402AB0A0;
struct D2ActiveRoomStrc;
unsigned short sub_00000001402AB0A0(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0

struct D2BoundingBoxStrc
{
    int nLeft;
    int nBottom;
    int nRight;
    int nTop;

    D2BoundingBoxStrc(int left, int right, int bottom, int top)
    {
        nLeft = left;
        nRight = right;
        nBottom = bottom;
        nTop = top;
    }
};
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc* room, D2BoundingBoxStrc* box, unsigned mask);   // 0x00000001402AB2B0

struct D2DrlgCoordsStrc
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

// Whether a unit of the given size fits at pPosition: inside the room's rectangle with a two-tile margin, and with
// no collision of mask 0x3F11 under it.
// 0x0000000140370470
int sub_0000000140370470(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pRect, D2CoordStrc* pPosition, int nSizeX, int nSizeY)
{
    D2_ASSERT(pRect);

    if (pRect->nWidth < 2 || pRect->nHeight < 2)
        return 0;

    if ((unsigned short)pPosition->nX <= pRect->nX + 2 || (unsigned short)pPosition->nY <= pRect->nY + 2)
        return 0;

    if ((unsigned short)pPosition->nX >= pRect->nX - nSizeX + pRect->nWidth || (unsigned short)pPosition->nY >= pRect->nY - nSizeY + pRect->nHeight)
        return 0;

    const int nY = pPosition->nY;
    const int nX = pPosition->nX;
    const int nWidth = nSizeX + 2;
    const int nHeight = nSizeY + 2;
    unsigned short nCollision;
    if (nWidth <= 1 && nHeight <= 1)
    {
        nCollision = sub_00000001402AB0A0((Room_1402AB0A0*)pRoom, nX, nY, 0x3F11);
    }
    else
    {
        const int nLeft = nX - ((unsigned int)nWidth >> 1);
        const int nBottom = nY - ((unsigned int)nHeight >> 1);
        D2BoundingBoxStrc tBox(nLeft, nLeft + nWidth - 1, nBottom, nBottom + nHeight - 1);
        nCollision = sub_00000001402AB2B0(pRoom, &tBox, 0x3F11);
    }
    if (nCollision)
        return 0;
    return 1;
}

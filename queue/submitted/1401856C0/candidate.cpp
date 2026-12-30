#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc
{
    char pad000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1400C5F30
{
    char pad000[0x1B2];
    unsigned char nSize;                    // 0x1B2
};
struct D2BoundingBoxStrc
{
    int nLeft;                              // 0x00
    int nBottom;                            // 0x04
    int nRight;                             // 0x08
    int nTop;                               // 0x0C
    D2BoundingBoxStrc(int nX, int nY, unsigned int nSizeX, unsigned int nSizeY)
    {
        nLeft = nX - nSizeX / 2;
        nRight = nLeft + nSizeX - 1;
        nBottom = nY - nSizeY / 2;
        nTop = nBottom + nSizeY - 1;
    }
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_0000000140180A70(D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140180A70
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
unsigned short sub_0000000140263540(D2ActiveRoomStrc* pRoom, D2BoundingBoxStrc* pBox, unsigned int nMask);   // 0x0000000140263540

static __forceinline unsigned char UNITS_GetVersion(const D2UnitStrc* pUnit) { return pUnit ? pUnit->nVersion : 0; }
static __forceinline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSizeX, unsigned int nSizeY, int nMask)
{
    if (nSizeX <= 1 && nSizeY <= 1)
        return sub_0000000140263330(pRoom, nX, nY, nMask);
    D2BoundingBoxStrc tBox(nX, nY, nSizeX, nSizeY);
    return sub_0000000140263540(pRoom, &tBox, nMask);
}

// Whether a missile of this kind has room to start at the place the unit aims at.
// 0x00000001401856C0
int sub_00000001401856C0(D2UnitStrc* pUnit, int nMissile)
{
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    const int nMask = 5;
    Record_1400C5F30* pStats = sub_00000001400C5F30(nVersion, nMissile);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    int nSize = 0;
    int nX = 0;
    int nY = 0;
    D2_ASSERT(pStats);
    if (!pRoom)
        return 0;
    sub_0000000140180A70(pUnit, &nX, &nY);
    if (!nX || !nY)
        return 0;
    nSize = pStats->nSize;
    return COLLISION_CheckMaskWithSizeXY(pRoom, nX, nY, nSize, nSize, nMask) == 0;
}

#include "D2Assert.h"
struct D2ActiveRoomStrc;struct Unit{int type;};struct Game{char pad[0x106];unsigned char version;};struct Record_1400C5F30{char aData[0x1cc];};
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
struct Room_140263330;
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs Unit is the same engine pointer represented by this minimal prefix view.
void sub_0000000140368A20(Game*,Unit*,int*,int*); // 0x0000000140368A20
// iblis: differs the same object under the type this unit uses
unsigned short sub_0000000140263330(Room_140263330*,int,int,int); // 0x0000000140263330
unsigned short sub_0000000140263540(D2ActiveRoomStrc*,D2BoundingBoxStrc*,unsigned); // 0x0000000140263540
inline unsigned short COLLISION_CheckMaskWithSizeXY(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nSizeX, unsigned int nSizeY, unsigned int nMask)
{
    if (nSizeX <= 1 && nSizeY <= 1)
        return sub_0000000140263330((Room_140263330*)pRoom, nX, nY, nMask);
    D2BoundingBoxStrc tBox(nX, nY, nSizeX, nSizeY);
    return sub_0000000140263540(pRoom, &tBox, nMask);
}

// Whether the skill's place is free for the missile, by the missile's size.
// 0x000000014036A8C0
int sub_000000014036A8C0(Game* pGame, Unit* pUnit, int nMissile)
{
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->version, nMissile);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    int nX = 0;
    int nY = 0;
    D2_ASSERT(pRecord);
    if (!pRoom)
        return 0;
    sub_0000000140368A20(pGame, pUnit, &nX, &nY);
    if (!nX || !nY)
        return 0;
    const int nSize = (unsigned char)pRecord->aData[0x1B2];
    return COLLISION_CheckMaskWithSizeXY(pRoom, nX, nY, nSize, nSize, 5) ? 0 : 1;
}

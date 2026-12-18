struct D2ActiveRoomStrc;
struct D2CoordStrc;

D2ActiveRoomStrc* sub_0000000140364E90(D2ActiveRoomStrc*, D2CoordStrc*, int, int, int, int, int, int, int); // 0x0000000140364E90
// 0x00000001403632F0
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithMaskPair(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nFlag, int nSize, int nMask, int nMoveMask, int nStep)
{
    return sub_0000000140364E90(pRoom, pCoord, nFlag, nSize, nMask, nMoveMask, nStep, 50, 1);
}

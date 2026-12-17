struct D2ActiveRoomStrc;
struct D2CoordStrc;

D2ActiveRoomStrc* sub_0000000140364E90(D2ActiveRoomStrc*, D2CoordStrc*, int, int, int, int, int, int, int); // 0x0000000140364E90
// 0x0000000140362F90
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithStep(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, int nStep)
{
    return sub_0000000140364E90(pRoom, pCoord, 0, nSize, nMask, nMask, nStep, 50, 1);
}

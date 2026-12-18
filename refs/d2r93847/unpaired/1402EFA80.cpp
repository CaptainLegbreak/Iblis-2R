struct D2DrlgRoomStrc;
struct D2ActiveRoomStrc { unsigned char pad0[0x18]; D2DrlgRoomStrc* pDrlgRoom; };
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*, int, int); // 0x000000014038DFB0
int sub_00000001403E1710(D2DrlgRoomStrc*, int, int); // 0x00000001403E1710
// 0x00000001402EFA80
int sub_00000001402EFA80(D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2ActiveRoomStrc* pContainingRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pContainingRoom)
        return 0;
    return sub_00000001403E1710(pContainingRoom->pDrlgRoom, nX, nY);
}

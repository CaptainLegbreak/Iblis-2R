struct D2DrlgTileRegion { unsigned char pad0[0x28]; int nRegion; };
struct D2DrlgRoomStrc;
D2DrlgTileRegion* sub_00000001403E2010(D2DrlgRoomStrc*, int, int); // 0x00000001403E2010
// 0x00000001403E1710
int sub_00000001403E1710(D2DrlgRoomStrc* pRoom, int nX, int nY)
{
    D2DrlgTileRegion* pRegion = sub_00000001403E2010(pRoom, nX / 5, nY / 5);
    if (pRegion)
        return pRegion->nRegion;
    return -1;
}

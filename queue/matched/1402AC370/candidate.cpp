// Collision test by kind: kinds 0 and 1 test one sub-tile, kind 2 uses the second single-tile test, kind 3 tests the
// 3x3 box around the point; any other kind returns 0xFFFF.
struct D2ActiveRoomStrc;
struct D2BoundingBoxStrc
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    D2BoundingBoxStrc() {}
};
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB7E0
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc* room,D2BoundingBoxStrc* box,unsigned mask);   // 0x00000001402AB2B0

// 0x00000001402AC370
unsigned short sub_00000001402AC370(D2ActiveRoomStrc* pRoom, int nX, int nY, int nKind, int nMask)
{
    switch (nKind)
    {
    case 0:
    case 1:
        return sub_00000001402AB0A0(pRoom, nX, nY, nMask);
    case 2:
        return COLLISION_CheckCollisionMaskWithAdjacentCells(pRoom, nX, nY, nMask);
    case 3:
    {
        D2BoundingBoxStrc rect;
        rect.nLeft = nX - 1;
        rect.nRight = nX + 1;
        rect.nTop = nY - 1;
        rect.nBottom = nY + 1;
        return sub_00000001402AB2B0(pRoom, &rect, nMask);
    }
    }
    return 0xFFFF;
}

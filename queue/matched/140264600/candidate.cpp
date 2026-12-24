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
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263A70
unsigned short sub_0000000140263540(D2ActiveRoomStrc* room,D2BoundingBoxStrc* box,unsigned mask);   // 0x0000000140263540

// 0x0000000140264600
unsigned short sub_0000000140264600(D2ActiveRoomStrc* pRoom, int nX, int nY, int nKind, int nMask)
{
    switch (nKind)
    {
    case 0:
    case 1:
        return sub_0000000140263330(pRoom, nX, nY, nMask);
    case 2:
        return COLLISION_CheckCollisionMaskWithAdjacentCells(pRoom, nX, nY, nMask);
    case 3:
    {
        D2BoundingBoxStrc rect;
        rect.nLeft = nX - 1;
        rect.nRight = nX + 1;
        rect.nTop = nY - 1;
        rect.nBottom = nY + 1;
        return sub_0000000140263540(pRoom, &rect, nMask);
    }
    }
    return 0xFFFF;
}

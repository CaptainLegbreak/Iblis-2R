// Collision test by kind: kinds 0 and 1 test one sub-tile, kind 2 uses the second single-tile test, kind 3 tests the
// 3x3 box around the point; any other kind returns 0xFFFF.
struct Room_1402AB0A0;
struct Rect_1402AC370
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    Rect_1402AC370() {}
};
unsigned short sub_00000001402AB0A0(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB7E0
unsigned short sub_00000001402AB2B0(Room_1402AB0A0* pRoom, Rect_1402AC370* pRect, int nMask);   // 0x00000001402AB2B0

// 0x00000001402AC370
unsigned short sub_00000001402AC370(Room_1402AB0A0* pRoom, int nX, int nY, int nKind, int nMask)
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
        Rect_1402AC370 rect;
        rect.nLeft = nX - 1;
        rect.nRight = nX + 1;
        rect.nTop = nY - 1;
        rect.nBottom = nY + 1;
        return sub_00000001402AB2B0(pRoom, &rect, nMask);
    }
    }
    return 0xFFFF;
}

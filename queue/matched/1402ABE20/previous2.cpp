struct Room_1402AB0A0;

struct D2BoundingBoxStrc
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    D2BoundingBoxStrc() {}
};

unsigned short sub_00000001402AB0A0(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);              // 0x00000001402AB0A0
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);              // 0x00000001402AB7E0
unsigned short sub_00000001402AB2B0(Room_1402AB0A0* pRoom, D2BoundingBoxStrc* pBox, int nMask);     // 0x00000001402AB2B0

// 0x00000001402ABE20
unsigned short sub_00000001402ABE20(Room_1402AB0A0* pRoom, int nX, int nY, int nSize, int nMask)
{
    switch (nSize)
    {
    case 0:
        return sub_00000001402AB0A0(pRoom, nX, nY, nMask);
    case 1:
    case 3:
    case 5:
        return COLLISION_CheckCollisionMaskWithAdjacentCells(pRoom, nX, nY, nMask);
    case 2:
    case 4:
    {
        D2BoundingBoxStrc tBox;
        tBox.nLeft = nX - 1;
        tBox.nRight = nX + 1;
        tBox.nTop = nY - 1;
        tBox.nBottom = nY + 1;
        return sub_00000001402AB2B0(pRoom, &tBox, nMask);
    }
    default:
        return 0xFFFF;
    }
}

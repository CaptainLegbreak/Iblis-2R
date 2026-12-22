struct D2ActiveRoomStrc;

struct D2BoundingBoxStrc
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    D2BoundingBoxStrc() {}
};

unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);              // 0x00000001402AB0A0
unsigned short COLLISION_CheckCollisionMaskWithAdjacentCells(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);              // 0x00000001402AB7E0
unsigned short sub_00000001402AB2B0(D2ActiveRoomStrc* room,D2BoundingBoxStrc* box,unsigned mask);   // 0x00000001402AB2B0

// 0x00000001402ABE20
unsigned short sub_00000001402ABE20(D2ActiveRoomStrc* pRoom, int nX, int nY, int nSize, int nMask)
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

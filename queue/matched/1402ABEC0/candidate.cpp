// Tests a room cell by mode: modes 0, 1 and 3 test the cell itself, modes 2 and 4 the 3x3 box around it, and any other
// mode passes.
struct Room_1402AB0A0;

struct Rect_1402ABEC0
{
    int nX0;
    int nY0;
    int nX1;
    int nY1;

    Rect_1402ABEC0(int nX, int nY, int nRadius)
    {
        nX0 = nX - nRadius;
        nX1 = nX + nRadius;
        nY0 = nY - nRadius;
        nY1 = nY + nRadius;
    }
};

unsigned short sub_00000001402AB0A0(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
int sub_00000001402ABB10(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);   // 0x00000001402ABB10
int sub_00000001402AB360(Room_1402AB0A0* pRoom, Rect_1402ABEC0* pRect, int nMask);   // 0x00000001402AB360

// 0x00000001402ABEC0
int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask)
{
    switch (nMode)
    {
    case 0:
        return sub_00000001402AB0A0(pRoom, nX, nY, nMask);
    case 1:
    case 3:
    case 5:
        return sub_00000001402ABB10(pRoom, nX, nY, nMask);
    case 2:
    case 4:
    {
        Rect_1402ABEC0 tRect(nX, nY, 1);
        return sub_00000001402AB360(pRoom, &tRect, nMask);
    }
    }
    return 1;
}

// Tests a room cell by mode: modes 0, 1 and 3 test the cell itself, modes 2 and 4 the 3x3 box around it, and any other
// mode passes.
struct Room_140263330;

struct Rect
{
    int nX0;
    int nY0;
    int nX1;
    int nY1;

    Rect(int nX, int nY, int nRadius)
    {
        nX0 = nX - nRadius;
        nX1 = nX + nRadius;
        nY0 = nY - nRadius;
        nY1 = nY + nRadius;
    }
};

unsigned short sub_0000000140263330(Room_140263330* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
int sub_0000000140263DA0(Room_140263330* pRoom, int nX, int nY, int nMask);   // 0x0000000140263DA0
int sub_00000001402635F0(Room_140263330* room,Rect* rect,unsigned mask);   // 0x00000001402635F0

// 0x0000000140264150
int sub_0000000140264150(Room_140263330* pRoom, int nX, int nY, int nMode, int nMask)
{
    switch (nMode)
    {
    case 0:
        return sub_0000000140263330(pRoom, nX, nY, nMask);
    case 1:
    case 3:
    case 5:
        return sub_0000000140263DA0(pRoom, nX, nY, nMask);
    case 2:
    case 4:
    {
        Rect tRect(nX, nY, 1);
        return sub_00000001402635F0(pRoom, &tRect, nMask);
    }
    }
    return 1;
}

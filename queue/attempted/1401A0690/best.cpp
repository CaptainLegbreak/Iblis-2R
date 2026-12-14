struct Widget_1401A0690;
extern Widget_1401A0690* g_0000000141EF6910;   // 0x0000000141EF6910

struct Size_1401A0690
{
    int nWidth;                                 // 0x00
    int nHeight;                                // 0x04
};

struct Rect_1401A0690
{
    Size_1401A0690 tPos;                        // 0x00
    Size_1401A0690 tSize;                       // 0x08
};

float sub_0000000140655E30();   // 0x0000000140655E30
Rect_1401A0690 sub_0000000140655F20(float fScale);   // 0x0000000140655F20
void sub_00000001401A0330(int nX, int nY, void* pArg3, void* pArg4, int nFlag);   // 0x00000001401A0330

// 0x00000001401A0690
void sub_00000001401A0690(void* pArg1, void* pArg2)
{
    Rect_1401A0690 tRect;
    if (g_0000000141EF6910)
        tRect = sub_0000000140655F20(sub_0000000140655E30());
    else
        tRect = Rect_1401A0690();
    Rect_1401A0690 tCopy = tRect;
    Size_1401A0690 tSize = tCopy.tSize;
    sub_00000001401A0330(tSize.nWidth / 2, tSize.nHeight / 2, pArg1, pArg2, 1);
}

struct Widget_140165050;
extern Widget_140165050* g_0000000141E076A8;   // 0x0000000141E076A8

struct Size_140165050
{
    int nWidth;                                 // 0x00
    int nHeight;                                // 0x04
};

struct Rect_140165050
{
    Size_140165050 tPos;                        // 0x00
    Size_140165050 tSize;                       // 0x08
};

float sub_00000001405E6500();   // 0x00000001405E6500
Rect_140165050 sub_00000001405E65F0(float fScale);   // 0x00000001405E65F0
void sub_0000000140164DD0(int nX, int nY, void* pArg3, void* pArg4, int nFlag);   // 0x0000000140164DD0

// 0x0000000140165050
void sub_0000000140165050(void* pArg1, void* pArg2)
{
    Rect_140165050 tRect;
    if (g_0000000141E076A8)
        tRect = sub_00000001405E65F0(sub_00000001405E6500());
    else
        tRect = Rect_140165050();
    Rect_140165050 tCopy = tRect;
    Size_140165050 tSize = tCopy.tSize;
    sub_0000000140164DD0(tSize.nWidth / 2, tSize.nHeight / 2, pArg1, pArg2, 1);
}

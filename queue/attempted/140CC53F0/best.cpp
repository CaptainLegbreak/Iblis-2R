struct sub_140CC53F0_Point
{
    int nX;
    int nY;
};

sub_140CC53F0_Point* sub_0000000140663EB0(void* pWidget, sub_140CC53F0_Point* pResult, int nFlags);   // 0x0000000140663EB0

struct sub_140CC53F0_Widget
{
    char pad0[0x78];
    int nX;
    int nY;
    char pad80[0xC8 - 0x80];
    char tChild[8];
};

// 0x0000000140CC53F0
void sub_0000000140CC53F0(sub_140CC53F0_Widget* pWidget)
{
    sub_140CC53F0_Point tTemp;
    sub_140CC53F0_Point tPos = *sub_0000000140663EB0(pWidget->tChild, &tTemp, 0);
    pWidget->nX = tPos.nX;
    pWidget->nY = tPos.nY;
}

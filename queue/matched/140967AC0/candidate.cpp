struct sub_0000000140967AC0Size
{
    int nWidth;
    int nHeight;
};

void sub_00000001409671F0(void* p, int nWidth, int nHeight);   // 0x00000001409671F0

// 0x0000000140967AC0
int sub_0000000140967AC0(const sub_0000000140967AC0Size* pSize, void* p)
{
    sub_00000001409671F0(p, pSize->nWidth * 4, pSize->nHeight * 4);
    return 0;
}

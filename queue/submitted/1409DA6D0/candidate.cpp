struct sub_00000001409DA6D0Size
{
    int nWidth;
    int nHeight;
};

void sub_00000001409D9E00(void* p, int nWidth, int nHeight);   // 0x00000001409D9E00

// 0x00000001409DA6D0
int sub_00000001409DA6D0(const sub_00000001409DA6D0Size* pSize, void* p)
{
    sub_00000001409D9E00(p, pSize->nWidth * 4, pSize->nHeight * 4);
    return 0;
}

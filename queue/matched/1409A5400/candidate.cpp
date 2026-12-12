struct sub_1409A5400_Size
{
    int nUnk0;
    int nUnk4;
    int nUnk8;
};

struct sub_1409A5400_Source
{
    void* pUnk0;
    sub_1409A5400_Size* pSize;
};

struct sub_1409A5400_Box
{
    int nUnk0;
    int nUnk4;
    int nUnk8;
    int nUnkC;
    int nUnk10;
};

struct sub_1409A5400_Target
{
    void* pUnk0;
    sub_1409A5400_Box* pBox;
};

// 0x00000001409A5400
void sub_00000001409A5400(sub_1409A5400_Source* pSource, sub_1409A5400_Target** ppTarget)
{
    sub_1409A5400_Box* pBox = (*ppTarget)->pBox;
    pBox->nUnkC = 0;
    pBox->nUnk10 = 0;
    pBox->nUnkC = 0;
    pBox->nUnk10 = 0;
    pBox->nUnk0 = pSource->pSize->nUnk4 * 3;
    // The second size is read into a local: written inline, the zero store to nUnk4 moves ahead of it.
    int nHeight = pSource->pSize->nUnk8;
    pBox->nUnk4 = 0;
    pBox->nUnk8 = nHeight * 3;
}

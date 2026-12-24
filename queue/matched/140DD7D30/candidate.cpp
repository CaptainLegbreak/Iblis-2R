struct Triple_140DD7D30
{
    int n00;
    int nX;
    int nY;
    int nZ;
};
void sub_0000000140DD78A0(int* pValue, int nMode, void* pContext);   // 0x0000000140DD78A0

// 0x0000000140DD7D30
void sub_0000000140DD7D30(Triple_140DD7D30* pTriple, int nMode, void* pContext)
{
    sub_0000000140DD78A0(&pTriple->nX, nMode, pContext);
    sub_0000000140DD78A0(&pTriple->nY, nMode, pContext);
    sub_0000000140DD78A0(&pTriple->nZ, nMode, pContext);
}

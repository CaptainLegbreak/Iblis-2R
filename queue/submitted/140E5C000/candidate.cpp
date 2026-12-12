struct Triple_140E5C000
{
    int n00;
    int nX;
    int nY;
    int nZ;
};
void sub_0000000140E5BB70(int* pValue, int nMode, void* pContext);   // 0x0000000140E5BB70

// 0x0000000140E5C000
void sub_0000000140E5C000(Triple_140E5C000* pTriple, int nMode, void* pContext)
{
    sub_0000000140E5BB70(&pTriple->nX, nMode, pContext);
    sub_0000000140E5BB70(&pTriple->nY, nMode, pContext);
    sub_0000000140E5BB70(&pTriple->nZ, nMode, pContext);
}

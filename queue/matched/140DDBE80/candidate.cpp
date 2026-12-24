struct Triple_140DDBE80
{
    int n00;
    int nX;
    int nY;
    int nZ;
};
void sub_000000014000251F(int* pValue, int nMode, void* pContext);   // 0x000000014000251F

// 0x0000000140DDBE80
void sub_0000000140DDBE80(Triple_140DDBE80* pTriple, int nMode, void* pContext)
{
    sub_000000014000251F(&pTriple->nX, nMode, pContext);
    sub_000000014000251F(&pTriple->nY, nMode, pContext);
    sub_000000014000251F(&pTriple->nZ, nMode, pContext);
}

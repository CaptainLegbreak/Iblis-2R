struct Triple_140E60400
{
    int n00;
    int nX;
    int nY;
    int nZ;
};
void sub_0000000140005113(int* pValue, int nMode, void* pContext);   // 0x0000000140005113

// 0x0000000140E60400
void sub_0000000140E60400(Triple_140E60400* pTriple, int nMode, void* pContext)
{
    sub_0000000140005113(&pTriple->nX, nMode, pContext);
    sub_0000000140005113(&pTriple->nY, nMode, pContext);
    sub_0000000140005113(&pTriple->nZ, nMode, pContext);
}

struct Data_0000000140E39600 { char pad0[0x2BEC]; int nFirst; int nSecond; int nThird; };
struct Object_0000000140E39600
{
    char pad0[0x1A8];
    int nState;
    char pad1AC[4];
    Data_0000000140E39600* pData;
};

// 0x0000000140E39600
int sub_0000000140E39600(Object_0000000140E39600* pObject, int** ppOut)
{
    int* pOut = *ppOut;
    if (!pOut || pObject->nState)
        return 8;
    Data_0000000140E39600* pData = pObject->pData;
    *pOut = pData->nFirst + (pData->nSecond + pData->nThird * 2) * 2;
    return 0;
}

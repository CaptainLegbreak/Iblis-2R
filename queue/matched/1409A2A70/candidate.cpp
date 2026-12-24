struct Result1409A2A70
{
    bool bA;
    bool bB;
    int nValue;
};

// 0x00000001409A2A70
Result1409A2A70* sub_00000001409A2A70(void* pThis, Result1409A2A70* pResult)
{
    pResult->bA = true;
    pResult->bB = false;
    pResult->nValue = 0;
    return pResult;
}

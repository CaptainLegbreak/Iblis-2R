struct Result141482DB0
{
    int nValue;
    int nExtra;
};

// 0x0000000141482DB0
Result141482DB0* sub_0000000141482DB0(char* pThis, Result141482DB0* pResult)
{
    pResult->nValue = *(int*)(pThis + 8);
    pResult->nExtra = 1;
    return pResult;
}

struct Result1415113B0
{
    int nValue;
    int nExtra;
};

// 0x00000001415113B0
Result1415113B0* sub_00000001415113B0(char* pThis, Result1415113B0* pResult)
{
    pResult->nValue = *(int*)(pThis + 8);
    pResult->nExtra = 0;
    return pResult;
}

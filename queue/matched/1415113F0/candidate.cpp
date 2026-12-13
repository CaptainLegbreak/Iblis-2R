struct Result1415113F0
{
    int nValue;
    int nExtra;
};

// 0x00000001415113F0
Result1415113F0* sub_00000001415113F0(char* pThis, Result1415113F0* pResult)
{
    pResult->nValue = *(int*)(pThis + 8);
    pResult->nExtra = 1;
    return pResult;
}

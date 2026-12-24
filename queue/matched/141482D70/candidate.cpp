struct Result141482D70
{
    int nValue;
    int nExtra;
};

// 0x0000000141482D70
Result141482D70* sub_0000000141482D70(char* pThis, Result141482D70* pResult)
{
    pResult->nValue = *(int*)(pThis + 8);
    pResult->nExtra = 0;
    return pResult;
}

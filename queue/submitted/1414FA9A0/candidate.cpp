struct Result1414FA9A0
{
    long long nKind;
    double dValue;
};

// 0x00000001414FA9A0
Result1414FA9A0* sub_00000001414FA9A0(void* pThis, Result1414FA9A0* pResult, double dValue)
{
    pResult->dValue = dValue;
    pResult->nKind = 1;
    return pResult;
}

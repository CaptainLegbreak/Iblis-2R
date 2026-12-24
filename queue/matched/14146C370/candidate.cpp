struct Result14146C370
{
    long long nKind;
    double dValue;
};

// 0x000000014146C370
Result14146C370* sub_000000014146C370(void* pThis, Result14146C370* pResult, double dValue)
{
    pResult->dValue = dValue;
    pResult->nKind = 1;
    return pResult;
}

// 0x000000014010A2E0
int sub_000000014010A2E0(void* pUnused, const int* pValue)
{
    int nValue = 6;
    if (pValue != nullptr)
    {
        nValue = *pValue;
    }
    return nValue == 1;
}

// 0x00000001400EB1D0
int sub_00000001400EB1D0(void* pUnused, const int* pValue)
{
    int nValue = 6;
    if (pValue != nullptr)
    {
        nValue = *pValue;
    }
    return nValue == 1;
}

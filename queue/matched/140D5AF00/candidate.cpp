// 0x0000000140D5AF00
bool sub_0000000140D5AF00(char* pThis, const unsigned int* pValue)
{
    unsigned int nValue = *pValue;
    if (nValue <= 4)
    {
        *(unsigned int*)(pThis + 0x48) = nValue;
        return true;
    }
    return false;
}

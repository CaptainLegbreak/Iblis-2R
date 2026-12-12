int sub_0000000140B26D40(void* pObject, int* pValue);   // 0x0000000140B26D40

// 0x0000000140B26EE0
int sub_0000000140B26EE0(void* pObject, int* pValue)
{
    int nValue = *pValue;
    int nUnused[4];
    (void)nUnused;
    if (sub_0000000140B26D40(pObject, &nValue))
    {
        return 0;
    }
    *pValue = nValue;
    return 1;
}

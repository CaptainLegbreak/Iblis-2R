int sub_0000000140D17CA0(void* pObject);   // 0x0000000140D17CA0
void sub_0000000140D19DC0(void* pObject, int nValue);   // 0x0000000140D19DC0

// 0x0000000140D65590
int sub_0000000140D65590(void* pObject)
{
    int nResult = sub_0000000140D17CA0(pObject);
    if (nResult)
    {
        return nResult;
    }
    sub_0000000140D19DC0(pObject, 0);
    return 0;
}

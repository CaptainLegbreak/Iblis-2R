int sub_0000000140D9BF70(void* pObject);   // 0x0000000140D9BF70
void sub_0000000140D9E090(void* pObject, int nValue);   // 0x0000000140D9E090

// 0x0000000140DE9860
int sub_0000000140DE9860(void* pObject)
{
    int nResult = sub_0000000140D9BF70(pObject);
    if (nResult)
    {
        return nResult;
    }
    sub_0000000140D9E090(pObject, 0);
    return 0;
}

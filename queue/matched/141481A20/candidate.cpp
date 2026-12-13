struct Object_1414553A0
{
    void* pHandle;
    char _unk0x8[0x18];
    int nOpen;
};
long long sub_0000000141443EE0(Object_1414553A0* pObject);   // 0x0000000141443EE0
int sub_000000014144B7F0(void* pHandle, long long nLength, unsigned long long* pValue, unsigned long long nCount);   // 0x000000014144B7F0

// 0x0000000141481A20
bool sub_0000000141481A20(void* pUnused, Object_1414553A0* pObject)
{
    unsigned long long nValue = 1;
    int nResult;
    if (pObject->nOpen == 0)
    {
        nResult = -1;
    }
    else
    {
        nResult = 1;
        long long nLength = sub_0000000141443EE0(pObject);
        if ((unsigned long long)nLength <= 1)
            nResult = sub_000000014144B7F0(pObject->pHandle, nLength, &nValue, 1);
    }
    return nResult == 0;
}

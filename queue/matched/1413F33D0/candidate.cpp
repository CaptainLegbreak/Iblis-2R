struct Object_1413C6D60
{
    void* pHandle;
    char _unk0x8[0x18];
    int nOpen;
};
long long sub_00000001413B58A0(Object_1413C6D60* pObject);   // 0x00000001413B58A0
int sub_00000001413BD1B0(void* pHandle, long long nLength, unsigned long long* pValue, unsigned long long nCount);   // 0x00000001413BD1B0

// 0x00000001413F33D0
bool sub_00000001413F33D0(void* pUnused, Object_1413C6D60* pObject)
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
        long long nLength = sub_00000001413B58A0(pObject);
        if ((unsigned long long)nLength <= 1)
            nResult = sub_00000001413BD1B0(pObject->pHandle, nLength, &nValue, 1);
    }
    return nResult == 0;
}

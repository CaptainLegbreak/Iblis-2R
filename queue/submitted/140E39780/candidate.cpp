struct Info_0000000140E39780 { char pad0[0x88]; int nValue; };
struct Device_0000000140E39780 { char pad0[0x1A38]; Info_0000000140E39780* pInfo; };
struct Object_0000000140E39780 { char pad0[0x1B0]; Device_0000000140E39780* pDevice; };

// 0x0000000140E39780
int sub_0000000140E39780(Object_0000000140E39780* pObject, int** ppValue)
{
    int* pValue = *ppValue;
    if (!pValue || !pObject->pDevice)
    {
        return 8;
    }
    Info_0000000140E39780* pInfo = pObject->pDevice->pInfo;
    if (!pInfo)
    {
        return 1;
    }
    *pValue = pInfo->nValue;
    return 0;
}

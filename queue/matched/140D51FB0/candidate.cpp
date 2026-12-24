struct Object_140D526A0
{
    char aUnk000[0x7E8];
    int* pVolume;   // 0x7E8
};

struct VolumeParams_140D52560;
bool sub_0000000140D52560(Object_140D526A0* pThis, VolumeParams_140D52560* pParams);   // 0x0000000140D52560
struct Params_140D526A0;
bool sub_0000000140D526A0(Object_140D526A0* pObject, Params_140D526A0* pParams);   // 0x0000000140D526A0

// Clamps the value to -10000..0, stores it, then applies it both ways; true when either changed something.
// 0x0000000140D51FB0
bool sub_0000000140D51FB0(Object_140D526A0* pThis, int* pValue)
{
    if (*pValue < -10000)
        *pValue = -10000;
    else if (*pValue > 0)
        *pValue = 0;
    int nValue = *pValue;
    *pThis->pVolume = nValue;
    bool bFirst = sub_0000000140D52560(pThis, (VolumeParams_140D52560*)pValue);
    return sub_0000000140D526A0(pThis, (Params_140D526A0*)pValue) | bFirst;
}

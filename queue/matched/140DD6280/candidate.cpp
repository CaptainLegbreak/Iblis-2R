struct Object_140DD6970
{
    char aUnk000[0x7E8];
    int* pVolume;   // 0x7E8
};

struct VolumeParams_140DD6830;
bool sub_0000000140DD6830(Object_140DD6970* pThis, VolumeParams_140DD6830* pParams);   // 0x0000000140DD6830
struct Params_140DD6970;
bool sub_0000000140DD6970(Object_140DD6970* pObject, Params_140DD6970* pParams);   // 0x0000000140DD6970

// Clamps the value to -10000..0, stores it, then applies it both ways; true when either changed something.
// 0x0000000140DD6280
bool sub_0000000140DD6280(Object_140DD6970* pThis, int* pValue)
{
    if (*pValue < -10000)
        *pValue = -10000;
    else if (*pValue > 0)
        *pValue = 0;
    int nValue = *pValue;
    *pThis->pVolume = nValue;
    bool bFirst = sub_0000000140DD6830(pThis, (VolumeParams_140DD6830*)pValue);
    return sub_0000000140DD6970(pThis, (Params_140DD6970*)pValue) | bFirst;
}

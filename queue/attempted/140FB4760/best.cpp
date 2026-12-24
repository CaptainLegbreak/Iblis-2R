struct Cache_140FB4760
{
    char pad00[0x20];
    bool bCached;                           // 0x20
    char pad21[0x3];
    float fCached;                          // 0x24
};

struct Settings_140FB4760 { char pad00[0x78]; float f78; };
struct Holder_140FB4760 { char pad00[0x10]; Settings_140FB4760* pSettings; };

struct Object_140FB4760
{
    char pad00[0x30];
    Cache_140FB4760 tCache;                 // 0x30
    char pad58[0x40];
    Holder_140FB4760* pHolder;              // 0x98
};

float sub_0000000140F81470(Cache_140FB4760* pCache); // 0x0000000140F81470

// 0x0000000140FB4760
float sub_0000000140FB4760(Object_140FB4760* pThis)
{
    Cache_140FB4760* pCache = &pThis->tCache;
    float fOffset = pThis->pHolder->pSettings->f78;
    float fValue;
    if (pCache->bCached)
    {
        fValue = pCache->fCached;
    }
    else
    {
        fValue = sub_0000000140F81470(pCache);
        pCache->fCached = fValue;
        pCache->bCached = true;
    }
    fValue += fOffset;
    if (fValue >= -1.0f)
        return fValue < 1.0f ? fValue : 1.0f;
    return -1.0f;
}

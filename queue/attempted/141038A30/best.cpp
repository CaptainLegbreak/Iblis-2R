struct Cache_141038A30
{
    char pad00[0x20];
    bool bCached;                           // 0x20
    char pad21[0x3];
    float fCached;                          // 0x24
};

struct Settings_141038A30 { char pad00[0x78]; float f78; };
struct Holder_141038A30 { char pad00[0x10]; Settings_141038A30* pSettings; };

struct Object_141038A30
{
    char pad00[0x30];
    Cache_141038A30 tCache;                 // 0x30
    char pad58[0x40];
    Holder_141038A30* pHolder;              // 0x98
};

float sub_0000000141005740(Cache_141038A30* pCache); // 0x0000000141005740

// 0x0000000141038A30
float sub_0000000141038A30(Object_141038A30* pThis)
{
    Cache_141038A30* pCache = &pThis->tCache;
    float fOffset = pThis->pHolder->pSettings->f78;
    float fValue;
    if (pCache->bCached)
    {
        fValue = pCache->fCached;
    }
    else
    {
        fValue = sub_0000000141005740(pCache);
        pCache->fCached = fValue;
        pCache->bCached = true;
    }
    fValue += fOffset;
    if (fValue >= -1.0f)
        return fValue < 1.0f ? fValue : 1.0f;
    return -1.0f;
}

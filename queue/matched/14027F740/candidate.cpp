struct Info_14027F740
{
    void* pData;                            // 0x00
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct Object_14027F740
{
    char unk0x00[0x40];
    void* pData;                            // 0x40
    int nWidth;                             // 0x48, fixed point 24.8
    int nOffsetX;                           // 0x4C
    int nOffsetY;                           // 0x50
    int nScale;                             // 0x54, fixed point 24.8
    char unk0x58[0xC];
    int nHeight;                            // 0x64, fixed point 24.8
    char unk0x68[0xBC];
    unsigned int dwFlags;                   // 0x124
};

Info_14027F740* sub_00000001402D4C60(Object_14027F740* pObject);   // 0x00000001402D4C60
void sub_000000014027F640(Object_14027F740* pObject, int nMode);   // 0x000000014027F640

// Takes the data and size from the object's info, resets the offsets and scale, refreshes it and marks it dirty.
// 0x000000014027F740
void sub_000000014027F740(Object_14027F740* pObject)
{
    if (!pObject)
        return;

    Info_14027F740* pInfo = sub_00000001402D4C60(pObject);
    if (!pInfo)
    {
        pObject->pData = nullptr;
        return;
    }

    pObject->pData = pInfo->pData;
    if (!pObject->pData)
        return;

    pInfo = sub_00000001402D4C60(pObject);
    pObject->nWidth = !pInfo ? 0 : pInfo->nWidth << 8;
    pObject->nOffsetX = 0;
    pObject->nOffsetY = 0;
    pObject->nScale = 0x100;
    pInfo = sub_00000001402D4C60(pObject);
    pObject->nHeight = (pInfo ? pInfo->nHeight : 0) << 8;
    sub_000000014027F640(pObject, 0);
    pObject->dwFlags |= 0x4000;
}

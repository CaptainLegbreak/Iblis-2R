struct Info_1402387A0
{
    void* pData;                            // 0x00
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct Object_1402387A0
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

Info_1402387A0* sub_000000014028B420(Object_1402387A0* pObject);   // 0x000000014028B420
void sub_00000001402386A0(Object_1402387A0* pObject, int nMode);   // 0x00000001402386A0

// Takes the data and size from the object's info, resets the offsets and scale, refreshes it and marks it dirty.
// 0x00000001402387A0
void sub_00000001402387A0(Object_1402387A0* pObject)
{
    if (!pObject)
        return;

    Info_1402387A0* pInfo = sub_000000014028B420(pObject);
    if (!pInfo)
    {
        pObject->pData = nullptr;
        return;
    }

    pObject->pData = pInfo->pData;
    if (!pObject->pData)
        return;

    pInfo = sub_000000014028B420(pObject);
    pObject->nWidth = !pInfo ? 0 : pInfo->nWidth << 8;
    pObject->nOffsetX = 0;
    pObject->nOffsetY = 0;
    pObject->nScale = 0x100;
    pInfo = sub_000000014028B420(pObject);
    pObject->nHeight = (pInfo ? pInfo->nHeight : 0) << 8;
    sub_00000001402386A0(pObject, 0);
    pObject->dwFlags |= 0x4000;
}

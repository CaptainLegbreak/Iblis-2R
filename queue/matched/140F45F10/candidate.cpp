void sub_0000000140794420(void* pData, int nId, int nSize);   // 0x0000000140794420
// iblis: differs this unit's own view of the types; same registers and sizes

struct Blob_140F45F10
{
    void* pData;    // +0x00
    int nSize;      // +0x08
    int nFormat;    // +0x0C
};

struct Source_140F45F10
{
    char pad00[0x10];
    int nType;      // +0x10
    char pad14[0x4C];
    int nId;        // +0x60
};

struct Owner_140F45F10
{
    char pad00[0x18];
    Source_140F45F10* pSource;   // +0x18

    bool Apply(const Blob_140F45F10* pBlob);
};

// 0x0000000140F45F10
bool Owner_140F45F10::Apply(const Blob_140F45F10* pBlob)
{
    Source_140F45F10* pInfo = pSource;
    if (!pInfo || !pBlob->pData || !pBlob->nSize || pBlob->nFormat != 4)
    {
        return false;
    }
    auto& vRef = pInfo->nId;
    switch (pInfo->nType)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        sub_0000000140794420(pBlob->pData, vRef, pBlob->nSize);
        return true;
    }
    return false;
}

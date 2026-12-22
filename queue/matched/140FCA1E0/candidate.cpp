void sub_0000000140805540(void* pData, int nId, int nSize);   // 0x0000000140805540
// iblis: differs this unit's own view of the types; same registers and sizes

struct Blob_140FCA1E0
{
    void* pData;    // +0x00
    int nSize;      // +0x08
    int nFormat;    // +0x0C
};

struct Source_140FCA1E0
{
    char pad00[0x10];
    int nType;      // +0x10
    char pad14[0x4C];
    int nId;        // +0x60
};

struct Owner_140FCA1E0
{
    char pad00[0x18];
    Source_140FCA1E0* pSource;   // +0x18

    bool Apply(const Blob_140FCA1E0* pBlob);
};

// 0x0000000140FCA1E0
bool Owner_140FCA1E0::Apply(const Blob_140FCA1E0* pBlob)
{
    Source_140FCA1E0* pInfo = pSource;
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
        sub_0000000140805540(pBlob->pData, vRef, pBlob->nSize);
        return true;
    }
    return false;
}

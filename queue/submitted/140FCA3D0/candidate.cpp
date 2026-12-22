// Uploads a 4-byte-per-element buffer when the target uses one of the packed formats.
struct Buffer_140FCA3D0
{
    void* pData;
    int nCount;
    int nStride;
};

struct Target_140FCA3D0
{
    char aPad0[0x10];
    int nFormat;
    char aPad14[0x50];
    int nHandle;
};

struct Uploader_140FCA3D0
{
    char aPad0[0x18];
    Target_140FCA3D0* pTarget;
};

void sub_0000000140805540(void* pData, int nHandle, int nCount);   // 0x0000000140805540
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140FCA3D0
bool sub_0000000140FCA3D0(Uploader_140FCA3D0* pUploader, const Buffer_140FCA3D0* pBuffer)
{
    Target_140FCA3D0* pTarget = pUploader->pTarget;
    if (!pTarget || !pBuffer->pData || !pBuffer->nCount || pBuffer->nStride != 4)
        return false;
    auto& vRef = pTarget->nHandle;
    switch (pTarget->nFormat)
    {
    case 3:
    case 4:
    case 5:
        sub_0000000140805540(pBuffer->pData, vRef, pBuffer->nCount);
        return true;
    }
    return false;
}

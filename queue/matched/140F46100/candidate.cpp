// Uploads a 4-byte-per-element buffer when the target uses one of the packed formats.
struct Buffer_140F46100
{
    void* pData;
    int nCount;
    int nStride;
};

struct Target_140F46100
{
    char aPad0[0x10];
    int nFormat;
    char aPad14[0x50];
    int nHandle;
};

struct Uploader_140F46100
{
    char aPad0[0x18];
    Target_140F46100* pTarget;
};

void sub_0000000140794420(void* pData, int nHandle, int nCount);   // 0x0000000140794420
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140F46100
bool sub_0000000140F46100(Uploader_140F46100* pUploader, const Buffer_140F46100* pBuffer)
{
    Target_140F46100* pTarget = pUploader->pTarget;
    if (!pTarget || !pBuffer->pData || !pBuffer->nCount || pBuffer->nStride != 4)
        return false;
    auto& vRef = pTarget->nHandle;
    switch (pTarget->nFormat)
    {
    case 3:
    case 4:
    case 5:
        sub_0000000140794420(pBuffer->pData, vRef, pBuffer->nCount);
        return true;
    }
    return false;
}

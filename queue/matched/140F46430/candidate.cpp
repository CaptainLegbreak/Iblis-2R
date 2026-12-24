struct Info_140F46430
{
    char _unk0x000[0xE0];
    unsigned int nFirstSize;        // 0x0E0
    char _unk0x0E4[0x24];
    unsigned int nSecondSize;       // 0x108
};

struct Target_140F46430
{
    char _unk0x00[0x10];
    int nType;                      // 0x10
    char _unk0x14[0x5C];
    Info_140F46430* pInfo;          // 0x70
};

struct Owner_140F46430
{
    char _unk0x00[0x18];
    Target_140F46430* pTarget;      // 0x18
};

struct Buffer_140F46430
{
    void* pData;                    // 0x00
    int nSize;                      // 0x08
    int nFormat;                    // 0x0C
};

void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

// For a type-6 target, hands a non-empty format-4 buffer on with an id built from the target's two sizes
// (in 4-byte units; 0 with no info). True when the buffer was taken.
// 0x0000000140F46430
bool sub_0000000140F46430(Owner_140F46430* pOwner, Buffer_140F46430* pBuffer)
{
    Target_140F46430* pTarget = pOwner->pTarget;
    if (!pTarget || pTarget->nType != 6)
        return false;
    void* pData = pBuffer->pData;
    if (!pData)
        return false;
    int nSize = pBuffer->nSize;
    if (!nSize || pBuffer->nFormat != 4)
        return false;
    Info_140F46430* pInfo = pTarget->pInfo;
    int nId = pInfo ? (pInfo->nSecondSize >> 2) + (pInfo->nFirstSize >> 2) : 0;
    sub_0000000140794420((unsigned int*)pData, nId, nSize);
    return true;
}

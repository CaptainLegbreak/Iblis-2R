// From the verified 0x1400EC250 unit.
struct Entry_1400EC250
{
    char aUnk00[0x4];
    int nId;            // 0x04
};

struct Vec2_1400EC2C0 { float x, y; };


struct Info_1400EC2C0
{
    unsigned short n0;              // 0x00
    unsigned short nWidth16;        // 0x02
    unsigned short n4;              // 0x04
    unsigned short nHeight16;       // 0x06
    char unk0x08[0x08];
    unsigned int nWidth;            // 0x10
    unsigned int nHeight;           // 0x14
};

struct Target_1400EC2C0
{
    int nKind;                      // 0x00
    char unk0x04[0x34];
    void* pInfo;                    // 0x38
};

static __forceinline unsigned int Width_1400EC2C0(const Target_1400EC2C0* pTarget)
{
    switch (pTarget->nKind)
    {
    case 2:
    case 4:
    case 5:
        return ((const Info_1400EC2C0*)pTarget->pInfo)->nWidth;
    default:
    {
        const Info_1400EC2C0* pInfo = (const Info_1400EC2C0*)pTarget->pInfo;
        return pInfo ? pInfo->nWidth16 : 0;
    }
    }
}

static __forceinline unsigned int Height_1400EC2C0(const Target_1400EC2C0* pTarget)
{
    switch (pTarget->nKind)
    {
    case 2:
    case 4:
    case 5:
        return ((const Info_1400EC2C0*)pTarget->pInfo)->nHeight;
    default:
    {
        const Info_1400EC2C0* pInfo = (const Info_1400EC2C0*)pTarget->pInfo;
        return pInfo ? pInfo->nHeight16 : 0;
    }
    }
}

int sub_00000001400EC670(void* pOwner, Entry_1400EC250* pEntry);   // 0x00000001400EC670
float sub_00000001400EC3D0(void* pOwner, Entry_1400EC250* pEntry, Vec2_1400EC2C0* pSize, int nValue, int nId);   // 0x00000001400EC3D0

// 0x00000001400EC2C0
float sub_00000001400EC2C0(void* pOwner, Entry_1400EC250* pEntry, void* pTarget, int nId)
{
    const Target_1400EC2C0* pTyped = (const Target_1400EC2C0*)pTarget;
    Vec2_1400EC2C0 tSize;
    switch (pTyped->nKind)
    {
    case 2:
    case 4:
    case 5:
        tSize.x = (float)Width_1400EC2C0(pTyped);
        tSize.y = (float)Height_1400EC2C0(pTyped);
        break;
    default:
        if (const int* pFixed = (const int*)pTyped->pInfo)
        {
            tSize.x = (float)pFixed[0] * 1.52587890625e-05f;
            tSize.y = (float)pFixed[1] * 1.52587890625e-05f;
        }
        break;
    }
    return sub_00000001400EC3D0(pOwner, pEntry, &tSize, sub_00000001400EC670( nullptr, pEntry), nId);
}

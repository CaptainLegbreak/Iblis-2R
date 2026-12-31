// From the verified 0x1400D4A90 unit.
struct Entry_1400D4A90
{
    char aUnk00[0x4];
    int nId;            // 0x04
};

struct Vec2_1400D4B00 { float x, y; };


struct Info_1400D4B00
{
    unsigned short n0;              // 0x00
    unsigned short nWidth16;        // 0x02
    unsigned short n4;              // 0x04
    unsigned short nHeight16;       // 0x06
    char unk0x08[0x08];
    unsigned int nWidth;            // 0x10
    unsigned int nHeight;           // 0x14
};

struct Target_1400D4B00
{
    int nKind;                      // 0x00
    char unk0x04[0x34];
    void* pInfo;                    // 0x38
};

static __forceinline unsigned int Width_1400D4B00(const Target_1400D4B00* pTarget)
{
    switch (pTarget->nKind)
    {
    case 2:
    case 4:
    case 5:
        return ((const Info_1400D4B00*)pTarget->pInfo)->nWidth;
    default:
        if (pTarget->pInfo)
            return ((const Info_1400D4B00*)pTarget->pInfo)->nWidth16;
        return 0;
    }
}

static __forceinline unsigned int Height_1400D4B00(const Target_1400D4B00* pTarget)
{
    switch (pTarget->nKind)
    {
    case 2:
    case 4:
    case 5:
        return ((const Info_1400D4B00*)pTarget->pInfo)->nHeight;
    default:
        if (pTarget->pInfo)
            return ((const Info_1400D4B00*)pTarget->pInfo)->nHeight16;
        return 0;
    }
}

int sub_00000001400D4EB0(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget);   // 0x00000001400D4EB0
// iblis: differs the declaring unit calls the second argument Unit; it is the same object as the Entry_1400D4A90 view here
float sub_00000001400D4C10(void* pOwner, Entry_1400D4A90* pEntry, Vec2_1400D4B00* pSize, int nValue, int nId);   // 0x00000001400D4C10

// The first argument of sub_00000001400D4EB0 is never read and the link removed it, so its value here is not known.
// 0x00000001400D4B00
float sub_00000001400D4B00(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget, int nId)
{
    const Target_1400D4B00* pTyped = (const Target_1400D4B00*)pTarget;
    Vec2_1400D4B00 tSize;
    switch (pTyped->nKind)
    {
    case 2:
    case 4:
    case 5:
        tSize.x = (float)Width_1400D4B00(pTyped);
        tSize.y = (float)Height_1400D4B00(pTyped);
        break;
    default:
        if (const int* pFixed = (const int*)pTyped->pInfo)
        {
            tSize.x = (float)pFixed[0] * 1.52587890625e-05f;
            tSize.y = (float)pFixed[1] * 1.52587890625e-05f;
        }
        break;
    }
    return sub_00000001400D4C10(pOwner, pEntry, &tSize, sub_00000001400D4EB0(nullptr, pEntry, pTarget), nId);
}

struct Resource_140D60F70
{
    char _unk000[0x1c0];
    unsigned char nFlags;       // 0x1C0
};

inline bool IsReady_140D60F70(const Resource_140D60F70* pResource)
{
    return (pResource->nFlags & 2) != 0;
}

struct Object_140D60F70
{
    char _unk000[0x38];
    void* pBound;                       // 0x038
    Resource_140D60F70* pExtra;         // 0x040
    int _unk048;                        // 0x048
    unsigned int nState;                // 0x04C
    char _unk050[0x38];
    Resource_140D60F70* pMain;          // 0x088
    char _unk090[0x1e0];
    Resource_140D60F70* pBoundTarget;   // 0x270
    char _unk278[0x220];
    Resource_140D60F70* pFirst;         // 0x498
    char _unk4A0[0x18];
    Resource_140D60F70* pSecond;        // 0x4B8
};

// 0x0000000140D60F70
int sub_0000000140D60F70(const Object_140D60F70* pThis, bool* pOut)
{
    if (!IsReady_140D60F70(pThis->pMain)
        || (pThis->pBound && pThis->pBoundTarget && !IsReady_140D60F70(pThis->pBoundTarget))
        || (pThis->pFirst && !IsReady_140D60F70(pThis->pFirst))
        || (pThis->pSecond && !IsReady_140D60F70(pThis->pSecond))
        || (pThis->pExtra && !IsReady_140D60F70(pThis->pExtra)))
    {
        *pOut = true;
        return 0;
    }
    if (!pOut)
        return 0x25;
    *pOut = (pThis->nState >> 5) & 1;
    return 0;
}

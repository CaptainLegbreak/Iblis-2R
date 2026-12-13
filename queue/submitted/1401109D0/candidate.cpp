#pragma pack(push, 4)
struct Entry_1401109D0
{
    char pad00[0x0C];                       // 0x00
    unsigned long long nOrder;              // 0x0C
    char pad14[0x0C];                       // 0x14
    float fDistance;                        // 0x20
    char pad24[0x1C];                       // 0x24
    unsigned int nPriority;                 // 0x40
    char pad44[4];                          // 0x44
    unsigned short nLayer;                  // 0x48
};
#pragma pack(pop)

// 0x00000001401109D0
int sub_00000001401109D0(const Entry_1401109D0* pLeft, const Entry_1401109D0* pRight, int bByDistance, int bByPriority)
{
    if (pLeft->nLayer > pRight->nLayer)
        return 1;
    if (pLeft->nLayer < pRight->nLayer)
        return 0;

    if (bByDistance)
    {
        if (pLeft->fDistance < pRight->fDistance)
            return 1;
        if (pLeft->fDistance > pRight->fDistance)
            return 0;
    }

    if (bByPriority)
    {
        if (pLeft->nPriority > pRight->nPriority)
            return 1;
        if (pLeft->nPriority < pRight->nPriority)
            return 0;
    }

    return pLeft->nOrder > pRight->nOrder;
}

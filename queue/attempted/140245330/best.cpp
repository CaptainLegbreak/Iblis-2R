// The offset from a path's position to the centre of its current point. The offset is taken only when neither side is
// longer than the longer side of the path's velocity; otherwise the velocity stays in the output.
#pragma pack(push, 1)
struct PathVector_140245330
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct PathPoint_140245330
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};

struct Path_140245330
{
    int nPosX;                              // 0x00
    int nPosY;                              // 0x04
    char _unk0x08[0x28];
    int nCurrentPoint;                      // 0x30
    char _unk0x34[0x1C];
    int nPathType;                          // 0x50
    char _unk0x54[0x42];
    PathVector_140245330 tVelocity;         // 0x96
    char _unk0x9E[0x2A];
    PathPoint_140245330 aPoints[1];         // 0xC8
};
#pragma pack(pop)

inline int Abs(int nValue)
{
    return nValue < 0 ? -nValue : nValue;
}

inline int PointToFixed(unsigned short nValue)
{
    return (nValue << 16) + 0x8000;
}

// 0x0000000140245330
int sub_0000000140245330(const Path_140245330* pPath, PathVector_140245330* pStep)
{
    *pStep = pPath->tVelocity;
    if (pPath->nPathType == 4)
        return 0;
    const int nPoint = pPath->nCurrentPoint;
    PathVector_140245330 tCenter;
    tCenter.nX = PointToFixed(pPath->aPoints[nPoint].nX);
    tCenter.nY = PointToFixed(pPath->aPoints[nPoint].nY);
    const int nX = tCenter.nX;
    const int nY = tCenter.nY;
    const int nLimit = Abs(pStep->nX) > Abs(pStep->nY) ? Abs(pStep->nX) : Abs(pStep->nY);
    const int nDeltaX = nX - pPath->nPosX;
    const int nDeltaY = nY - pPath->nPosY;
    if (Abs(nDeltaX) <= nLimit && Abs(nDeltaY) <= nLimit)
    {
        pStep->nX = nDeltaX;
        pStep->nY = nDeltaY;
        return 1;
    }
    return 0;
}

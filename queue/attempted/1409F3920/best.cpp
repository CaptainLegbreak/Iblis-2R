struct Point_1409F3920
{
    int nX;
    int nY;
};

struct Path_1409F3920
{
    char pad0[2];
    short nCount;                // 0x02
    char pad4[8 - 4];
    Point_1409F3920* pPoints;    // 0x08
    unsigned char* pKinds;       // 0x10
};

struct Owner_1409F3920
{
    char pad0[0x28];
    Path_1409F3920* pPath;       // 0x28
    char pad30[0x59 - 0x30];
    bool bRecording;             // 0x59
};

// 0x00000001409F3920
void sub_00000001409F3920(Owner_1409F3920* pOwner, int nX, int nY, bool bSmooth)
{
    Path_1409F3920* pPath = pOwner->pPath;
    if (pOwner->bRecording)
    {
        short nIndex = pPath->nCount;
        pPath->pPoints[nIndex].nX = nX >> 10;
        pPath->pPoints[nIndex].nY = nY >> 10;
        pPath->pKinds[nIndex] = bSmooth ? 1 : 2;
    }
    pPath->nCount++;
}

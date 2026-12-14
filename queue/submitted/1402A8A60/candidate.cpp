struct PathPoint_1402A8A60
{
    unsigned short nX;                  // 0x00
    unsigned short nY;                  // 0x02
};

struct Path_1402A8A60
{
    unsigned short nFracX;              // 0x00
    unsigned short nX;                  // 0x02
    unsigned short nFracY;              // 0x04
    unsigned short nY;                  // 0x06
    char _unk08[0x28];
    int n30;                            // 0x30
    int n34;                            // 0x34
    char _unk38[0x90];
    PathPoint_1402A8A60 tTarget;        // 0xC8
};

void sub_00000001402D5790(Path_1402A8A60* pPath, PathPoint_1402A8A60 tFrom, PathPoint_1402A8A60* pTarget);   // 0x00000001402D5790

struct Mover_1402A8A60
{
    PathPoint_1402A8A60 tPosition;      // 0x00
    PathPoint_1402A8A60 tTarget;        // 0x04
    char _unk08[0x30];
    Path_1402A8A60* pPath;              // 0x38
};

// Sets the path's target, lets the path adjust it from the current position, and stores the result.
// Returns 0 when the adjusted target is the mover's own position, else 1.
// 0x00000001402A8A60
int sub_00000001402A8A60(Mover_1402A8A60* pMover)
{
    Path_1402A8A60* pPath = pMover->pPath;
    pPath->n30 = 0;
    PathPoint_1402A8A60 tTarget = pMover->tTarget;
    pPath->tTarget = tTarget;
    PathPoint_1402A8A60 tFrom;
    tFrom.nX = pPath->nX;
    tFrom.nY = pPath->nY;
    sub_00000001402D5790(pPath, tFrom, &tTarget);
    if (pMover->tPosition.nX == tTarget.nX && pMover->tPosition.nY == tTarget.nY)
        return 0;
    pPath->tTarget = tTarget;
    pPath->n34 = 1;
    return 1;
}

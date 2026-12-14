struct Path_1402A88C0 {
    unsigned char pad00[0x30];
    int nStep;                     // 0x30
    int nFirstResult;              // 0x34
    unsigned char pad38[0x8C];
    int nDirection;                // 0xC4
};

struct Unit_1402A7440 {
    unsigned char pad00[0x38];
    Path_1402A88C0* pPath;         // 0x38
};

int sub_00000001402A7440(Unit_1402A7440* pUnit);   // 0x00000001402A7440

// Runs the path search with direction -4; when it finds something, retries with -2 and, if that gives the same result, with 2.
// 0x00000001402A88C0
int sub_00000001402A88C0(Unit_1402A7440* pUnit)
{
    Path_1402A88C0* pPath = pUnit->pPath;
    pPath->nStep = 0;
    pPath->nDirection = -4;
    int nFirst = sub_00000001402A7440(pUnit);
    if (!nFirst)
        return 0;
    pPath->nFirstResult = nFirst;
    pPath->nDirection = -2;
    int nDelta = sub_00000001402A7440(pUnit) - nFirst;
    if (!nDelta)
    {
        pPath->nDirection = 2;
        nDelta = sub_00000001402A7440(pUnit) - nFirst;
    }
    pPath->nDirection = -4;
    return nFirst + nDelta;
}

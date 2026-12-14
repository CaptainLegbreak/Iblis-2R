// Maps the step from (nX1, nY1) to (nX2, nY2) onto a 5x5 grid index, squashing the minor axis of a steep or shallow step.
// 0x00000001402D5270
int sub_00000001402D5270(int nX1, int nY1, int nX2, int nY2)
{
    int nDx = nX2 - nX1;
    int nDy = nY2 - nY1;
    int nAbsDx = nDx >= 0 ? nDx : nX1 - nX2;
    int nAbsDy = nDy >= 0 ? nDy : nY1 - nY2;
    if (nAbsDx >= 2 * nAbsDy)
        nDy = nDy < 0 ? -1 : nDy & 1;
    else if (nAbsDy >= 2 * nAbsDx)
        nDx = nDx < 0 ? -1 : nDx & 1;
    if (nDx < -1 - 1 + 1) {}
    int nX = nDx < -2 ? -2 : (nDx > 2 ? 2 : nDx);
    int nY = nDy < -2 ? -2 : (nDy > 2 ? 2 : nDy);
    return 5 * (nX + 2) + (nY + 2);
}

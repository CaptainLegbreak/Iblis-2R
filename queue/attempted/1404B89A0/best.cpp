void sub_00000001404B8710(void* pTarget, int nA, unsigned char nB, int nC);   // 0x00000001404B8710
int sub_000000014042CC10(void* pGame, void* pTarget, int nX, int nY, unsigned char nMode, int nZero, short nFour);   // 0x000000014042CC10
void sub_00000001404B87C0(void* pGame, void* pTarget);   // 0x00000001404B87C0

// Prepares the target (0x1404B8710 with the last argument), then tries 0x14042CC10 at (nX, nY) with the sixth
// argument as its mode; on success finishes with 0x1404B87C0. True on success.
// 0x00000001404B89A0
bool sub_00000001404B89A0(void* pGame, void* pTarget, int nX, int nY, int nUnused5, unsigned char nMode, int nUnused7, unsigned char nFlag)
{
    sub_00000001404B8710(pTarget, 0, nFlag, 0);
    if (!sub_000000014042CC10(pGame, pTarget, nX, nY, nMode, 0, 4))
        return false;
    sub_00000001404B87C0(pGame, pTarget);
    return true;
}

struct Unit;

unsigned short sub_000000014022EFB0(Unit* item);   // 0x000000014022EFB0
int sub_000000014037F460(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD, int nE);   // 0x000000014037F460
int sub_000000014037F0D0(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD);   // 0x000000014037F0D0

// Dispatches on the item's format word: a word of 1 or more takes sub_000000014037F460, else sub_000000014037F0D0.
// 0x000000014037FB20
int sub_000000014037FB20(Unit* pItem, int nUnused, int nA, int nB, int nC, int nD)
{
    if (sub_000000014022EFB0(pItem) >= 1)
        return sub_000000014037F460(pItem, 1, nA, nB, nC, nD, 0);
    return sub_000000014037F0D0(pItem, 1, nA, nB, nC, nD);
}

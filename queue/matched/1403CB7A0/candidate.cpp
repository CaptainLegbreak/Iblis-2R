struct Unit;

unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
int sub_00000001403CB110(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD, int nE);   // 0x00000001403CB110
int sub_00000001403CAD80(Unit* pItem, int nFlag, int nA, int nB, int nC, int nD);   // 0x00000001403CAD80

// Dispatches on the item's format word: a word of 1 or more takes sub_00000001403CB110, else sub_00000001403CAD80.
// 0x00000001403CB7A0
int sub_00000001403CB7A0(Unit* pItem, int nUnused, int nA, int nB, int nC, int nD)
{
    if (sub_0000000140275C80(pItem) >= 1)
        return sub_00000001403CB110(pItem, 1, nA, nB, nC, nD, 0);
    return sub_00000001403CAD80(pItem, 1, nA, nB, nC, nD);
}

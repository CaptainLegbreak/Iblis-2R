typedef void (*Callback_1401C4350)(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);

struct Unit_14023D4E0;
struct Unit_140236970;
struct Inventory;
struct Unit;
bool sub_000000014023D4E0(Unit_14023D4E0* pUnit);   // 0x000000014023D4E0
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory* p);   // 0x000000014023FBB0
void sub_00000001401C3490(void* pArg1, void* pArg2, void* pArg3, int nArg4, void* pArg5, void* pArg6);   // 0x00000001401C3490
void sub_00000001401C3690(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);   // 0x00000001401C3690
void sub_00000001401C3F50(void* pArg1, void* pArg2, int* pFirst, int* pSecond, void* pArg5, int* pThird, int* pFourth, void* pArg8, void* pArg9, Callback_1401C4350 pfnCallback, int nArg11, int nArg12);   // 0x00000001401C3F50

// For a unit that 0x14023D4E0 accepts, runs 0x1401C3F50 with 0x1401C3690 as its callback; otherwise clears the
// first two results and runs 0x1401C3490 with the unit's cursor item (from its inventory, when it has one).
// 0x00000001401C4230
void sub_00000001401C4230(unsigned char bArg1, void* pUnit, void* pArg3, void* pUnused, int nArg5, int* pFirst, int* pSecond, int* pThird, int* pFourth)
{
    if (sub_000000014023D4E0((Unit_14023D4E0*)pUnit))
    {
        sub_00000001401C3F50((void*)(unsigned long long)bArg1, pUnit, pFirst, pSecond, nullptr, pThird, pFourth, nullptr, pArg3, sub_00000001401C3690, 0, nArg5);
        return;
    }
    Inventory* pInventory = (Inventory*)sub_0000000140236970((Unit_140236970*)pUnit);
    Unit* pItem = pInventory ? sub_000000014023FBB0(pInventory) : nullptr;
    *pFirst = 0;
    *pSecond = 0;
    sub_00000001401C3490(pUnit, pFirst, pSecond, nArg5, pArg3, pItem);
}

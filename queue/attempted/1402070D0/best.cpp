typedef void (*Callback_1402071F0)(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);

struct Unit_1402844D0;
struct Unit_14027D6D0;
struct Inventory;
struct Unit;
bool sub_00000001402844D0(Unit_1402844D0* pUnit);   // 0x00000001402844D0
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
Unit* sub_0000000140286B70(Inventory* p);   // 0x0000000140286B70
void sub_0000000140206270(void* pArg1, void* pArg2, void* pArg3, int nArg4, void* pArg5, void* pArg6);   // 0x0000000140206270
void sub_0000000140206470(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7, void* pArg8, void* pArg9, void* pArg10);   // 0x0000000140206470
void sub_0000000140206D30(void* pArg1, void* pArg2, int* pFirst, int* pSecond, void* pArg5, int* pThird, int* pFourth, void* pArg8, void* pArg9, Callback_1402071F0 pfnCallback, int nArg11, int nArg12);   // 0x0000000140206D30

// For a unit that 0x1402844D0 accepts, runs 0x140206D30 with 0x140206470 as its callback; otherwise clears the
// first two results and runs 0x140206270 with the unit's cursor item (from its inventory, when it has one).
// 0x00000001402070D0
void sub_00000001402070D0(unsigned char bArg1, void* pUnit, void* pArg3, void* pUnused, int nArg5, int* pFirst, int* pSecond, int* pThird, int* pFourth)
{
    if (sub_00000001402844D0((Unit_1402844D0*)pUnit))
    {
        sub_0000000140206D30((void*)(unsigned long long)bArg1, pUnit, pFirst, pSecond, nullptr, pThird, pFourth, nullptr, pArg3, sub_0000000140206470, 0, nArg5);
        return;
    }
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0((Unit_14027D6D0*)pUnit);
    Unit* pItem = pInventory ? sub_0000000140286B70(pInventory) : nullptr;
    *pFirst = 0;
    *pSecond = 0;
    sub_0000000140206270(pUnit, pFirst, pSecond, nArg5, pArg3, pItem);
}

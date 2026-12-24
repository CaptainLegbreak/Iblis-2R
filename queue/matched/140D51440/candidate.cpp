// Prepares the screen's value list for the owner's current setting: fails with 0x2B when it cannot, otherwise clears
// every value and finishes the list.
struct sub_0000000140D51440_Owner
{
    char pad0x000[0x7F4];
    int nSetting;                               // 0x7F4
};

struct sub_0000000140D51440_List
{
    char pad0x00[0x08];
    int* pValues;                               // 0x08
    int nCount;                                 // 0x10
};

struct sub_0000000140D51440_Screen
{
    char pad0x000[0x28];
    sub_0000000140D51440_Owner* pOwner;         // 0x28
    char pad0x030[0x1B0];
    sub_0000000140D51440_List tList;            // 0x1E0
};

int sub_0000000140D6BAD0(sub_0000000140D51440_List* pList, int nSetting);   // 0x0000000140D6BAD0
void sub_0000000140D6BB70(sub_0000000140D51440_List* pList);   // 0x0000000140D6BB70

// 0x0000000140D51440
int sub_0000000140D51440(sub_0000000140D51440_Screen* pScreen)
{
    sub_0000000140D51440_List* pList = &pScreen->tList;
    if (sub_0000000140D6BAD0(pList, pScreen->pOwner->nSetting))
        return 0x2B;
    if (pList->pValues)
    {
        for (int i = 0; i < pList->nCount; ++i)
            pList->pValues[i] = 0;
    }
    sub_0000000140D6BB70(pList);
    return 0;
}

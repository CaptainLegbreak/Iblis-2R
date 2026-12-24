// 0x0000000140F38840  passes the owner's mode to every item, refreshes the owner twice, and marks it ready

struct Item_140F38840;

struct Owner_140F38840
{
    char aUnk00[0x12C];
    bool bReady;                                     // +0x12C
    char aUnk12D[0x23];
    int nMode;                                       // +0x150
    char aUnk154[0x04];
    Item_140F38840** ppItems;                        // +0x158
    unsigned int nItemCount;                         // +0x160
};

void sub_0000000140F37450(Item_140F38840* pItem, int nMode);   // 0x0000000140F37450
void sub_0000000140F38230(void* pOwner, bool bFlag);   // 0x0000000140F38230
// iblis: differs this caller sets only the low byte of the flag (mov dl, 1), so the flag is a bool here; the other declarations take an int
void sub_0000000140F38620(char* pOwner);   // 0x0000000140F38620

// 0x0000000140F38840
bool sub_0000000140F38840(Owner_140F38840* pOwner)
{
    Item_140F38840** ppItem = pOwner->ppItems;
    Item_140F38840** ppEnd = ppItem + pOwner->nItemCount;
    int nMode = pOwner->nMode;
    for (; ppItem != ppEnd; ++ppItem)
    {
        if (*ppItem)
            sub_0000000140F37450(*ppItem, nMode);
    }
    sub_0000000140F38230(pOwner, true);
    sub_0000000140F38620((char*)pOwner);
    pOwner->bReady = true;
    return true;
}

// 0x0000000140FBCB10  passes the owner's mode to every item, refreshes the owner twice, and marks it ready

struct Item_140FBCB10;

struct Owner_140FBCB10
{
    char aUnk00[0x12C];
    bool bReady;                                     // +0x12C
    char aUnk12D[0x23];
    int nMode;                                       // +0x150
    char aUnk154[0x04];
    Item_140FBCB10** ppItems;                        // +0x158
    unsigned int nItemCount;                         // +0x160
};

void sub_0000000140FBB720(Item_140FBCB10* pItem, int nMode);   // 0x0000000140FBB720
void sub_0000000140FBC500(void* pOwner, bool bFlag);   // 0x0000000140FBC500
// iblis: differs this caller sets only the low byte of the flag (mov dl, 1), so the flag is a bool here; the other declarations take an int
void sub_0000000140FBC8F0(char* pOwner);   // 0x0000000140FBC8F0

// 0x0000000140FBCB10
bool sub_0000000140FBCB10(Owner_140FBCB10* pOwner)
{
    Item_140FBCB10** ppItem = pOwner->ppItems;
    Item_140FBCB10** ppEnd = ppItem + pOwner->nItemCount;
    int nMode = pOwner->nMode;
    for (; ppItem != ppEnd; ++ppItem)
    {
        if (*ppItem)
            sub_0000000140FBB720(*ppItem, nMode);
    }
    sub_0000000140FBC500(pOwner, true);
    sub_0000000140FBC8F0((char*)pOwner);
    pOwner->bReady = true;
    return true;
}

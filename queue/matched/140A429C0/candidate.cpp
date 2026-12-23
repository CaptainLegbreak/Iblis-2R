// Dispatches on the kind byte at offset 4: kind 0 and kind 1 each go to their own handler.
struct Node_140A42DA0
{
    int unk0;
    unsigned char nKind;   // 0x04
};

struct Pool_140A429E0;
void sub_0000000140A429E0(Pool_140A429E0* pPool, Node_140A42DA0* pNode);   // 0x0000000140A429E0
struct Owner_140A42DA0;
void sub_0000000140A42DA0(Owner_140A42DA0* pThis, Node_140A42DA0* pNode);   // 0x0000000140A42DA0

// 0x0000000140A429C0
void sub_0000000140A429C0(void* pContext, Node_140A42DA0* pItem)
{
    unsigned char nKind = pItem->nKind;
    if (nKind == 0)
        sub_0000000140A429E0((Pool_140A429E0*)pContext, pItem);
    else if (nKind == 1)
        sub_0000000140A42DA0((Owner_140A42DA0*)pContext, pItem);
}

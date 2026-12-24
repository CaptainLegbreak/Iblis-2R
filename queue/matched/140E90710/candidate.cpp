struct Owner_140E90710
{
    char pad0[0x70];
    void* pName;            // 0x70
};

struct Node_140E90710
{
    char pad0[0x10];
    Owner_140E90710* pOwner;    // 0x10
    char pad18[0x40 - 0x18];
    void* pName;            // 0x40
};

struct Item_140E90710
{
    char pad0[0x30];
    Node_140E90710* pNode;  // 0x30
};

struct sub_0000000140FB47F0Params;
extern sub_0000000140FB47F0Params g_0000000141DCBDC8;   // 0x0000000141DCBDC8
void sub_0000000140E904A0(void* pName, Owner_140E90710* pOwner, Item_140E90710* pItem);   // 0x0000000140E904A0

// 0x0000000140E90710
int sub_0000000140E90710(Item_140E90710* pItem)
{
    Node_140E90710* pNode = pItem->pNode;
    Owner_140E90710* pOwner = !pNode ? nullptr : pNode->pOwner;
    void* pName = pNode->pName;
    if (!pName)
    {
        void* pOwnerName = pNode->pOwner->pName;
        pName = pOwnerName ? pOwnerName : ((char*)&g_0000000141DCBDC8);
    }
    sub_0000000140E904A0(pName, pOwner, pItem);
    return 0;
}

struct Owner_140F14A40
{
    char pad0[0x70];
    void* pName;            // 0x70
};

struct Node_140F14A40
{
    char pad0[0x10];
    Owner_140F14A40* pOwner;    // 0x10
    char pad18[0x40 - 0x18];
    void* pName;            // 0x40
};

struct Item_140F14A40
{
    char pad0[0x30];
    Node_140F14A40* pNode;  // 0x30
};

struct sub_0000000141038AC0Params;
extern sub_0000000141038AC0Params g_0000000141EBB198;   // 0x0000000141EBB198
void sub_0000000140F147D0(void* pName, Owner_140F14A40* pOwner, Item_140F14A40* pItem);   // 0x0000000140F147D0

// 0x0000000140F14A40
int sub_0000000140F14A40(Item_140F14A40* pItem)
{
    Node_140F14A40* pNode = pItem->pNode;
    Owner_140F14A40* pOwner = !pNode ? nullptr : pNode->pOwner;
    void* pName = pNode->pName;
    if (!pName)
    {
        void* pOwnerName = pNode->pOwner->pName;
        pName = pOwnerName ? pOwnerName : ((char*)&g_0000000141EBB198);
    }
    sub_0000000140F147D0(pName, pOwner, pItem);
    return 0;
}

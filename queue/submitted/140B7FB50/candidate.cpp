typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Node_140B7FB50
{
    void* pData;                    // 0x00
    Node_140B7FB50* pNext;          // 0x08
};

struct Owner_140B7FB50
{
    char pad00[0x1C];
    unsigned int nFlags;            // 0x1C
    char pad20[0x38];
    Node_140B7FB50* pList;          // 0x58
};

// Replaces the owner's list; frees the old one first when the owner owns it.
// 0x0000000140B7FB50
int sub_0000000140B7FB50(Owner_140B7FB50* pOwner, Node_140B7FB50* pList)
{
    if (!pOwner)
        return 0x2B;
    if (pOwner->nFlags & 1)
    {
        Node_140B7FB50* pNode = pOwner->pList;
        if (pNode != pList && pNode)
        {
            do
            {
                Node_140B7FB50* pNext = pNode->pNext;
                gpfn_0000000141997548(pNode->pData);
                pNode->pData = 0;
                gpfn_0000000141997548(pNode);
                pNode = pNext;
            } while (pNode);
        }
        pOwner->nFlags &= ~1u;
    }
    pOwner->pList = pList;
    return 0;
}

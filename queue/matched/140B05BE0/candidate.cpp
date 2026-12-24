typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Node_140B05BE0
{
    void* pData;                    // 0x00
    Node_140B05BE0* pNext;          // 0x08
};

struct Owner_140B05BE0
{
    char pad00[0x1C];
    unsigned int nFlags;            // 0x1C
    char pad20[0x38];
    Node_140B05BE0* pList;          // 0x58
};

// Replaces the owner's list; frees the old one first when the owner owns it.
// 0x0000000140B05BE0
int sub_0000000140B05BE0(Owner_140B05BE0* pOwner, Node_140B05BE0* pList)
{
    if (!pOwner)
        return 0x2B;
    if (pOwner->nFlags & 1)
    {
        Node_140B05BE0* pNode = pOwner->pList;
        if (pNode != pList && pNode)
        {
            do
            {
                Node_140B05BE0* pNext = pNode->pNext;
                gpfn_00000001418A86E8(pNode->pData);
                pNode->pData = 0;
                gpfn_00000001418A86E8(pNode);
                pNode = pNext;
            } while (pNode);
        }
        pOwner->nFlags &= ~1u;
    }
    pOwner->pList = pList;
    return 0;
}

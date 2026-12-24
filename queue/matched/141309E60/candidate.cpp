// Erases a red-black subtree whose nodes hold a string: frees the right side recursively, the string's heap buffer, then the node, walking left.
struct String_141309E60
{
    union
    {
        char aBuf[0x10];
        char* pPtr;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
};

struct Node_141309E60
{
    Node_141309E60* pLeft;                  // 0x00
    Node_141309E60* pParent;                // 0x08
    Node_141309E60* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
    String_141309E60 tValue;                // 0x20
    char aUnk40[0x08];                      // 0x40
};

void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0

// 0x0000000141309E60
void sub_0000000141309E60(void* pTree, void* pHead, Node_141309E60* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_0000000141309E60(pTree, pHead, pNode->pRight);
        Node_141309E60* pErase = pNode;
        pNode = pNode->pLeft;
        if (pErase->tValue.nCapacity >= 0x10)
            sub_0000000140752EC0(pErase->tValue.pPtr, pErase->tValue.nCapacity + 1);
        pErase->tValue.nSize = 0;
        pErase->tValue.nCapacity = 0xF;
        pErase->tValue.aBuf[0] = 0;
        sub_0000000140752EC0(pErase, 0x48);
    }
}

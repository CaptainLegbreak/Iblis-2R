// Erases a red-black subtree whose nodes hold a string: frees the right side recursively, the string's heap buffer, then the node, walking left.
struct String_141398CC0
{
    union
    {
        char aBuf[0x10];
        char* pPtr;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18
};

struct Node_141398CC0
{
    Node_141398CC0* pLeft;                  // 0x00
    Node_141398CC0* pParent;                // 0x08
    Node_141398CC0* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
    String_141398CC0 tValue;                // 0x20
    char aUnk40[0x08];                      // 0x40
};

void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90

// 0x0000000141398CC0
void sub_0000000141398CC0(void* pTree, void* pHead, Node_141398CC0* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_0000000141398CC0(pTree, pHead, pNode->pRight);
        Node_141398CC0* pErase = pNode;
        pNode = pNode->pLeft;
        if (pErase->tValue.nCapacity >= 0x10)
            sub_00000001407C3A90(pErase->tValue.pPtr, pErase->tValue.nCapacity + 1);
        pErase->tValue.nSize = 0;
        pErase->tValue.nCapacity = 0xF;
        pErase->tValue.aBuf[0] = 0;
        sub_00000001407C3A90(pErase, 0x48);
    }
}

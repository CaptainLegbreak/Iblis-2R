// Erases a red-black subtree whose nodes hold a string and a vector of strings: frees the right side recursively,
// then the vector (its strings and storage), the key string's heap buffer and the node, walking left.
struct String_1412DD530
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;   // 0x10
    unsigned long long nCapacity;   // 0x18
};

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0
void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast);   // 0x00000001412DD530

struct Vector_141441200
{
    String_1412DD530* pFirst;               // 0x00
    String_1412DD530* pLast;                // 0x08
    String_1412DD530* pEnd;                 // 0x10
};

struct Node_141441200
{
    Node_141441200* pLeft;                  // 0x00
    Node_141441200* pParent;                // 0x08
    Node_141441200* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
    String_1412DD530 tKey;                  // 0x20
    Vector_141441200 tValues;               // 0x40
};

// 0x0000000141441200
void sub_0000000141441200(void* pTree, void* pHead, Node_141441200* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_0000000141441200(pTree, pHead, pNode->pRight);
        Node_141441200* pErase = pNode;
        pNode = pNode->pLeft;
        if (pErase->tValues.pFirst)
        {
            sub_00000001412DD530(pErase->tValues.pFirst, pErase->tValues.pLast);
            sub_0000000140752EC0(pErase->tValues.pFirst,
                (unsigned long long)((char*)pErase->tValues.pEnd - (char*)pErase->tValues.pFirst) & ~0x1Full);
            pErase->tValues.pFirst = nullptr;
            pErase->tValues.pLast = nullptr;
            pErase->tValues.pEnd = nullptr;
        }
        if (pErase->tKey.nCapacity >= 0x10)
            sub_0000000140752EC0(pErase->tKey.pData, pErase->tKey.nCapacity + 1);
        pErase->tKey.nSize = 0;
        pErase->tKey.nCapacity = 0xF;
        pErase->tKey.aBuffer[0] = 0;
        sub_0000000140752EC0(pErase, 0x58);
    }
}

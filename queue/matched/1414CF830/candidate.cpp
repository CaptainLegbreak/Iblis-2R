// Erases a red-black subtree whose nodes hold a string and a vector of strings: frees the right side recursively,
// then the vector (its strings and storage), the key string's heap buffer and the node, walking left.
struct String_14136BD90
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;   // 0x10
    unsigned long long nCapacity;   // 0x18
};

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90
void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast);   // 0x000000014136BD90

struct Vector_1414CF830
{
    String_14136BD90* pFirst;               // 0x00
    String_14136BD90* pLast;                // 0x08
    String_14136BD90* pEnd;                 // 0x10
};

struct Node_1414CF830
{
    Node_1414CF830* pLeft;                  // 0x00
    Node_1414CF830* pParent;                // 0x08
    Node_1414CF830* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
    String_14136BD90 tKey;                  // 0x20
    Vector_1414CF830 tValues;               // 0x40
};

// 0x00000001414CF830
void sub_00000001414CF830(void* pTree, void* pHead, Node_1414CF830* pNode)
{
    while (!pNode->bIsNil)
    {
        sub_00000001414CF830(pTree, pHead, pNode->pRight);
        Node_1414CF830* pErase = pNode;
        pNode = pNode->pLeft;
        if (pErase->tValues.pFirst)
        {
            sub_000000014136BD90(pErase->tValues.pFirst, pErase->tValues.pLast);
            sub_00000001407C3A90(pErase->tValues.pFirst,
                (unsigned long long)((char*)pErase->tValues.pEnd - (char*)pErase->tValues.pFirst) & ~0x1Full);
            pErase->tValues.pFirst = nullptr;
            pErase->tValues.pLast = nullptr;
            pErase->tValues.pEnd = nullptr;
        }
        if (pErase->tKey.nCapacity >= 0x10)
            sub_00000001407C3A90(pErase->tKey.pData, pErase->tKey.nCapacity + 1);
        pErase->tKey.nSize = 0;
        pErase->tKey.nCapacity = 0xF;
        pErase->tKey.aBuffer[0] = 0;
        sub_00000001407C3A90(pErase, 0x58);
    }
}

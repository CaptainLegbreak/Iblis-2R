struct Key_1409EC900
{
    unsigned long long nFirst;     // 0x00
    unsigned long long nSecond;    // 0x08
};

inline bool sub_00000001409EC900_Less(const Key_1409EC900& tLeft, const Key_1409EC900& tRight)
{
    return tLeft.nFirst < tRight.nFirst && tLeft.nSecond < tRight.nSecond;
}

struct Node_1409EC900
{
    Node_1409EC900* pRoot;          // 0x00 (the head node keeps the root here)
    Node_1409EC900* pLeft;          // 0x08
    Node_1409EC900* pRight;         // 0x10
    char aUnk18[0x8];
    Key_1409EC900 tKey;             // 0x20
    void* pValue;                   // 0x30
    int nValue;                     // 0x38
};

struct Tree_1409EC900
{
    char aUnk00[0x50];
    Node_1409EC900 tHead;           // 0x50
};

typedef void (*Callback_1409EC900)(void* pValue, int nValue);

// Finds the entry for the key and, when there is one, passes its value to the callback.
// 0x00000001409EC900
void sub_00000001409EC900(const Key_1409EC900* pKey, Callback_1409EC900 pfnCallback, Tree_1409EC900* pTree)
{
    Node_1409EC900* pEnd = &pTree->tHead;
    Node_1409EC900* pBest = pEnd;
    for (Node_1409EC900* pNode = pEnd->pRoot; pNode; )
    {
        if (sub_00000001409EC900_Less(pNode->tKey, *pKey))
        {
            pNode = pNode->pRight;
        }
        else
        {
            pBest = pNode;
            pNode = pNode->pLeft;
        }
    }
    if (pBest != pEnd && !sub_00000001409EC900_Less(*pKey, pBest->tKey))
    {
        pfnCallback(pBest->pValue, pBest->nValue);
    }
}

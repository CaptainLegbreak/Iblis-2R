struct Key_140A5F640
{
    unsigned long long nFirst;     // 0x00
    unsigned long long nSecond;    // 0x08
};

inline bool sub_0000000140A5F640_Less(const Key_140A5F640& tLeft, const Key_140A5F640& tRight)
{
    return tLeft.nFirst < tRight.nFirst && tLeft.nSecond < tRight.nSecond;
}

struct Node_140A5F640
{
    Node_140A5F640* pRoot;          // 0x00 (the head node keeps the root here)
    Node_140A5F640* pLeft;          // 0x08
    Node_140A5F640* pRight;         // 0x10
    char aUnk18[0x8];
    Key_140A5F640 tKey;             // 0x20
    void* pValue;                   // 0x30
    int nValue;                     // 0x38
};

struct Tree_140A5F640
{
    char aUnk00[0x50];
    Node_140A5F640 tHead;           // 0x50
};

typedef void (*Callback_140A5F640)(void* pValue, int nValue);

// Finds the entry for the key and, when there is one, passes its value to the callback.
// 0x0000000140A5F640
void sub_0000000140A5F640(const Key_140A5F640* pKey, Callback_140A5F640 pfnCallback, Tree_140A5F640* pTree)
{
    Node_140A5F640* pEnd = &pTree->tHead;
    Node_140A5F640* pBest = pEnd;
    for (Node_140A5F640* pNode = pEnd->pRoot; pNode; )
    {
        if (sub_0000000140A5F640_Less(pNode->tKey, *pKey))
        {
            pNode = pNode->pRight;
        }
        else
        {
            pBest = pNode;
            pNode = pNode->pLeft;
        }
    }
    if (pBest != pEnd && !sub_0000000140A5F640_Less(*pKey, pBest->tKey))
    {
        pfnCallback(pBest->pValue, pBest->nValue);
    }
}

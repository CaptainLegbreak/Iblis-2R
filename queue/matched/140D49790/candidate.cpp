extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_140D49790
{
    const char* pText;
    unsigned long long nLength;
};

// A tree node keyed by name, with a kind byte.
struct Node_140D49790
{
    void* pUnused;                          // 0x00
    Node_140D49790* pRight;                 // 0x08
    Node_140D49790* pLeft;                  // 0x10
    unsigned long long nFlags;              // 0x18
    Key_140D49790 tKey;                     // 0x20
    char pad30[8];                          // 0x30
    unsigned char nKind;                    // 0x38
};

struct Node_140D46520;
extern Node_140D46520 g_0000000141D23BF8;   // 0x0000000141D23BF8
// iblis: differs the tree's head, whose first word is the root
extern void* g_0000000141D23C20;   // 0x0000000141D23C20
// iblis: differs the name being looked up, text then length

inline int CompareText_140D49790(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}

// Whether the current name is in the tree with kind 7.
// 0x0000000140D49790
bool sub_0000000140D49790()
{
    unsigned long long nLength = (*(Key_140D49790*)&g_0000000141D23C20).nLength;
    if (!nLength)
        return false;
    Node_140D49790* pHead = (Node_140D49790*)&g_0000000141D23BF8;
    Node_140D49790* pFound = pHead;
    const char* pText = (*(Key_140D49790*)&g_0000000141D23C20).pText;
    for (Node_140D49790* pNode = (*(Node_140D49790**)&g_0000000141D23BF8); pNode;)
    {
        if (CompareText_140D49790(pNode->tKey.pText, pNode->tKey.nLength, pText, nLength) >= 0)
        {
            pFound = pNode;
            pNode = pNode->pRight;
        }
        else
            pNode = pNode->pLeft;
    }
    if (pFound == pHead)
        return false;
    if (CompareText_140D49790(pText, nLength, pFound->tKey.pText, pFound->tKey.nLength) < 0)
        return false;
    return pFound->nKind == 7;
}

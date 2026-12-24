extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Key_140CC5920
{
    const char* pText;
    unsigned long long nLength;
};

// A tree node keyed by name, with a kind byte.
struct Node_140CC5920
{
    void* pUnused;                          // 0x00
    Node_140CC5920* pRight;                 // 0x08
    Node_140CC5920* pLeft;                  // 0x10
    unsigned long long nFlags;              // 0x18
    Key_140CC5920 tKey;                     // 0x20
    char pad30[8];                          // 0x30
    unsigned char nKind;                    // 0x38
};

struct Node_140CC30C0;
extern Node_140CC30C0 g_0000000141C349D8;   // 0x0000000141C349D8
struct Key_140CC5830;
extern Key_140CC5830 g_0000000141C34A00;   // 0x0000000141C34A00

inline int CompareText_140CC5920(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

// Whether the current name is in the tree with kind 5 or 6.
// 0x0000000140CC5920
bool sub_0000000140CC5920()
{
    unsigned long long nLength = (*(Key_140CC5920*)&g_0000000141C34A00).nLength;
    if (!nLength)
        return false;
    Node_140CC5920* pHead = (Node_140CC5920*)&g_0000000141C349D8;
    Node_140CC5920* pFound = pHead;
    const char* pText = (*(Key_140CC5920*)&g_0000000141C34A00).pText;
    for (Node_140CC5920* pNode = (*(Node_140CC5920**)&g_0000000141C349D8); pNode;)
    {
        if (CompareText_140CC5920(pNode->tKey.pText, pNode->tKey.nLength, pText, nLength) >= 0)
        {
            pFound = pNode;
            pNode = pNode->pRight;
        }
        else
            pNode = pNode->pLeft;
    }
    if (pFound == pHead)
        return false;
    if (CompareText_140CC5920(pText, nLength, pFound->tKey.pText, pFound->tKey.nLength) < 0)
        return false;
    return (unsigned char)(pFound->nKind - 5) <= 1;
}

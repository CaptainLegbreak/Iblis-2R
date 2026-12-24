struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct RBTree_140BEE7E0
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_1407AFBB0* sub_0000000140BEE7E0(RBTree_140BEE7E0* pTree, RBNode_1407AFBB0* pZ);   // 0x0000000140BEE7E0

struct Pair_140BE9C30
{
    char pad0x00[0x18];
    int n18;                            // 0x18
    int n1C;                            // 0x1C
};

struct Message_140BE9C30
{
    char pad0x00[0x18];
    Pair_140BE9C30* p18;                // 0x18
    int n20;                            // 0x20
};

extern Message_140BE9C30* g_0000000141D207F0;   // 0x0000000141D207F0

struct Entry_140BE9C30
{
    RBNode_1407AFBB0 node;              // 0x00
    char pad0x19[0x28 - sizeof(RBNode_1407AFBB0)];
    unsigned long long nKey;            // 0x28
    char pad0x30[0x58 - 0x30];
    Message_140BE9C30 message;          // 0x58
};

struct D2Object140BE5890Strc;
struct D2Object140BE5870Strc;
void* sub_0000000140BE5890(D2Object140BE5890Strc* pObject);   // 0x0000000140BE5890
void* sub_0000000140BE5870(D2Object140BE5870Strc* pObject);   // 0x0000000140BE5870

struct Request_140BE9C30
{
    char pad0x00[0x18];
    unsigned long long nKey;            // 0x18
};

struct Owner_140BE9C30
{
    char pad0x00[0x88];
    RBTree_140BEE7E0 entries;           // 0x88
};

static inline Pair_140BE9C30* GetPair_140BE9C30(const Message_140BE9C30* pMessage, const Message_140BE9C30* pDefault)
{
    Pair_140BE9C30* p = pMessage->p18;
    if (!p)
        p = pDefault->p18;
    return p;
}

static inline RBNode_1407AFBB0* Next_140BE9C30(RBNode_1407AFBB0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    RBNode_1407AFBB0* pUp = pNode->pParent;
    while (pNode == pUp->pRight)
    {
        pNode = pUp;
        pUp = pUp->pParent;
    }
    if (pNode->pRight != pUp)
        pNode = pUp;
    return pNode;
}

// Removes the first entry whose key and message match the request's, if any.
// 0x0000000140BE9C30
void sub_0000000140BE9C30(Owner_140BE9C30* pThis, Request_140BE9C30* pRequest)
{
    RBNode_1407AFBB0* pEnd = (RBNode_1407AFBB0*)&pThis->entries;
    RBNode_1407AFBB0* pNode = pThis->entries.pLeftmost;
    if (pNode == pEnd)
        return;
    Message_140BE9C30* pDefault = g_0000000141D207F0;
    Message_140BE9C30* pMessage = (Message_140BE9C30*)sub_0000000140BE5870(
        (D2Object140BE5870Strc*)sub_0000000140BE5890((D2Object140BE5890Strc*)pRequest));
    do
    {
        Entry_140BE9C30* pEntry = (Entry_140BE9C30*)pNode;
        if (pEntry->message.n20 == pMessage->n20)
        {
            Pair_140BE9C30* pWant = GetPair_140BE9C30(pMessage, pDefault);
            Pair_140BE9C30* pHave = GetPair_140BE9C30(&pEntry->message, pDefault);
            if (pHave->n18 == pWant->n18 && pHave->n1C == pWant->n1C && pEntry->nKey == pRequest->nKey)
            {
                sub_0000000140BEE7E0(&pThis->entries, pNode);
                return;
            }
        }
        pNode = Next_140BE9C30(pNode);
    } while (pNode != pEnd);
}

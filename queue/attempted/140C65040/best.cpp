struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct RBTree_140C69C30
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
RBNode_140820CD0* sub_0000000140C69C30(RBTree_140C69C30* pTree, RBNode_140820CD0* pZ);   // 0x0000000140C69C30

struct Pair_140C65040
{
    char pad0x00[0x18];
    int n18;                            // 0x18
    int n1C;                            // 0x1C
};

struct Message_140C65040
{
    char pad0x00[0x18];
    Pair_140C65040* p18;                // 0x18
    int n20;                            // 0x20
};

extern Message_140C65040* g_0000000141E0F9B8;   // 0x0000000141E0F9B8

struct Entry_140C65040
{
    RBNode_140820CD0 node;              // 0x00
    char pad0x19[0x28 - sizeof(RBNode_140820CD0)];
    unsigned long long nKey;            // 0x28
    char pad0x30[0x58 - 0x30];
    Message_140C65040 message;          // 0x58
};

struct D2Object140C60CA0Strc;
struct D2Object140C60C80Strc;
void* sub_0000000140C60CA0(D2Object140C60CA0Strc* pObject);   // 0x0000000140C60CA0
void* sub_0000000140C60C80(D2Object140C60C80Strc* pObject);   // 0x0000000140C60C80

struct Request_140C65040
{
    char pad0x00[0x18];
    unsigned long long nKey;            // 0x18
};

struct Owner_140C65040
{
    char pad0x00[0x88];
    RBTree_140C69C30 entries;           // 0x88
};

static inline Pair_140C65040* GetPair_140C65040(const Message_140C65040* pMessage, const Message_140C65040* pDefault)
{
    Pair_140C65040* p = pMessage->p18;
    if (!p)
        p = pDefault->p18;
    return p;
}

static inline RBNode_140820CD0* Next_140C65040(RBNode_140820CD0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
        return pNode;
    }
    RBNode_140820CD0* pUp = pNode->pParent;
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
// 0x0000000140C65040
void sub_0000000140C65040(Owner_140C65040* pThis, Request_140C65040* pRequest)
{
    RBNode_140820CD0* pEnd = (RBNode_140820CD0*)&pThis->entries;
    RBNode_140820CD0* pNode = pThis->entries.pLeftmost;
    if (pNode == pEnd)
        return;
    Message_140C65040* pDefault = g_0000000141E0F9B8;
    Message_140C65040* pMessage = (Message_140C65040*)sub_0000000140C60C80(
        (D2Object140C60C80Strc*)sub_0000000140C60CA0((D2Object140C60CA0Strc*)pRequest));
    do
    {
        Entry_140C65040* pEntry = (Entry_140C65040*)pNode;
        if (pEntry->message.n20 == pMessage->n20)
        {
            Pair_140C65040* pWant = GetPair_140C65040(pMessage, pDefault);
            Pair_140C65040* pHave = GetPair_140C65040(&pEntry->message, pDefault);
            if (pHave->n18 == pWant->n18 && pHave->n1C == pWant->n1C && pEntry->nKey == pRequest->nKey)
            {
                sub_0000000140C69C30(&pThis->entries, pNode);
                return;
            }
        }
        pNode = Next_140C65040(pNode);
    } while (pNode != pEnd);
}

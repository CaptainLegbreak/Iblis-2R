
// 0x140BEE7E0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140BEE7E0 {
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
void sub_00000001407AFBB0(RBNode_1407AFBB0** ppRoot, RBNode_1407AFBB0* pNode, RBNode_1407AFBB0* pParent);   // 0x00000001407AFBB0
struct sub_0000000140B9D4C0_Object;
void sub_0000000140B9D4C0(sub_0000000140B9D4C0_Object* pThis);   // 0x0000000140B9D4C0

struct RBTree_140BEE7E0
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};

static inline RBNode_1407AFBB0* Minimum_140BEE7E0(RBNode_1407AFBB0* pNode)
{
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    return pNode;
}

static inline RBNode_1407AFBB0* Maximum_140BEE7E0(RBNode_1407AFBB0* pNode)
{
    while (pNode->pRight)
        pNode = pNode->pRight;
    return pNode;
}

// Unlinks pNode from the red-black tree (rebalancing when a black node leaves), destroys its value, frees it and returns the node that
// followed it in order.
// 0x0000000140BEE7E0
static __declspec(noinline) RBNode_1407AFBB0* sub_0000000140BEE7E0(RBTree_140BEE7E0* pTree, RBNode_1407AFBB0* pZ)
{
    RBNode_1407AFBB0* pNext = pZ;
    if (pNext->pRight)
    {
        pNext = Minimum_140BEE7E0(pNext->pRight);
    }
    else
    {
        RBNode_1407AFBB0* pUp = pNext->pParent;
        while (pNext == pUp->pRight)
        {
            pNext = pUp;
            pUp = pUp->pParent;
        }
        if (pNext->pRight != pUp)
            pNext = pUp;
    }

    RBNode_1407AFBB0* pX;
    RBNode_1407AFBB0* pXParent;
    if (pZ->pLeft && pZ->pRight)
    {
        RBNode_1407AFBB0* pY = pNext;
        pX = pY->pRight;
        pZ->pLeft->pParent = pY;
        pY->pLeft = pZ->pLeft;
        if (pZ->pRight != pY)
        {
            pXParent = pY->pParent;
            if (pX)
                pX->pParent = pY->pParent;
            pY->pParent->pLeft = pX;
            pY->pRight = pZ->pRight;
            pZ->pRight->pParent = pY;
        }
        else
        {
            pXParent = pY;
        }
        if (pTree->pRoot == pZ)
            pTree->pRoot = pY;
        else if (pZ->pParent->pLeft == pZ)
            pZ->pParent->pLeft = pY;
        else
            pZ->pParent->pRight = pY;
        pY->pParent = pZ->pParent;
        char nColor = pY->nColor;
        pY->nColor = pZ->nColor;
        pZ->nColor = nColor;
    }
    else
    {
        pX = pZ->pLeft ? pZ->pLeft : pZ->pRight;
        pXParent = pZ->pParent;
        if (pX)
            pX->pParent = pXParent;
        if (pTree->pRoot == pZ)
            pTree->pRoot = pX;
        else if (pZ->pParent->pLeft == pZ)
            pZ->pParent->pLeft = pX;
        else
            pZ->pParent->pRight = pX;
        if (pTree->pLeftmost == pZ)
        {
            if (!pZ->pRight)
                pTree->pLeftmost = pZ->pParent;
            else
                pTree->pLeftmost = Minimum_140BEE7E0(pX);
        }
        if (pTree->pRightmost == pZ)
        {
            if (!pZ->pLeft)
                pTree->pRightmost = pZ->pParent;
            else
                pTree->pRightmost = Maximum_140BEE7E0(pX);
        }
    }
    if (pZ->nColor == 1)
        sub_00000001407AFBB0(&pTree->pRoot, pX, pXParent);
    sub_0000000140B9D4C0((sub_0000000140B9D4C0_Object*)((char*)pZ + 0x28));
    sub_0000000140B3AC60()->Free(pZ);
    --pTree->nCount;
    return pNext;
}
}

// 0x140BE5890's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140BE5890 {
struct D2Object140BE5890Strc
{
    char pad0x00[0x30];
    void* p30;                          // 0x30
};

extern D2Object140BE5890Strc* ChannelInvitation_default_instance_;   // 0x0000000141D207E8

// Returns the object's own value, or the default object's when it has none.
// 0x0000000140BE5890
static __declspec(noinline) void* sub_0000000140BE5890(D2Object140BE5890Strc* pObject)
{
    void* p = pObject->p30;
    if (!p)
    {
        p = ChannelInvitation_default_instance_->p30;
    }
    return p;
}
}

// 0x140BE5870's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140BE5870 {
struct D2Object140BE5870Strc
{
    char pad0x00[0x18];
    void* p18;                          // 0x18
};

extern D2Object140BE5870Strc* ChannelDescription_default_instance_;   // 0x0000000141D20800

// Returns the object's own value, or the default object's when it has none.
// 0x0000000140BE5870
static __declspec(noinline) void* sub_0000000140BE5870(D2Object140BE5870Strc* pObject)
{
    void* p = pObject->p18;
    if (!p)
    {
        p = ChannelDescription_default_instance_->p18;
    }
    return p;
}
}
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
__forceinline RBNode_1407AFBB0* call_140BEE7E0(RBTree_140BEE7E0* a0, RBNode_1407AFBB0* const& a1) { return (RBNode_1407AFBB0*)callee_140BEE7E0::sub_0000000140BEE7E0((callee_140BEE7E0::RBTree_140BEE7E0*)a0, (callee_140BEE7E0::RBNode_1407AFBB0*)a1); }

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
// iblis: differs the default message is read through this unit's own layout of it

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
__forceinline void* call_140BE5890(D2Object140BE5890Strc* a0) { return (void*)callee_140BE5890::sub_0000000140BE5890((callee_140BE5890::D2Object140BE5890Strc*)a0); }
__forceinline void* call_140BE5870(D2Object140BE5870Strc* a0) { return (void*)callee_140BE5870::sub_0000000140BE5870((callee_140BE5870::D2Object140BE5870Strc*)a0); }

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
    Message_140BE9C30* o_pDefault = g_0000000141D207F0;
    Message_140BE9C30*& pDefault = o_pDefault;
    Message_140BE9C30* pMessage = (Message_140BE9C30*)call_140BE5870(
        (D2Object140BE5870Strc*)call_140BE5890((D2Object140BE5890Strc*)pRequest));
    do
    {
        Entry_140BE9C30* pEntry = (Entry_140BE9C30*)pNode;
        if (pEntry->message.n20 == pMessage->n20)
        {
            Pair_140BE9C30* pWant = GetPair_140BE9C30(pMessage, pDefault);
            Pair_140BE9C30* pHave = GetPair_140BE9C30(&pEntry->message, pDefault);
            if (pHave->n18 == pWant->n18 && pHave->n1C == pWant->n1C && pEntry->nKey == pRequest->nKey)
            {
                call_140BEE7E0(&pThis->entries, pNode);
                return;
            }
        }
        pNode = Next_140BE9C30(pNode);
    } while (pNode != pEnd);
}

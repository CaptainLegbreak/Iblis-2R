struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
struct RBTree_1407AF620
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
struct RBTree_1410C3780;
RBNode_1407AFBB0* sub_00000001407AF620(RBTree_1407AF620* pTree, RBNode_1407AFBB0* pZ);   // 0x00000001407AF620
RBNode_1407AFBB0* sub_00000001410C3780(RBTree_1410C3780* pTree, RBNode_1407AFBB0* pZ);   // 0x00000001410C3780
struct Owner_1410C3500;
void sub_00000001410C3500(Owner_1410C3500* pThis);   // 0x00000001410C3500
int sub_0000000140AFD2C0(void* pMulti, void* pEasy);   // 0x0000000140AFD2C0

struct CallbackImpl_1410C2C40
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const int& nCode, void* pResponse, void* pBody);   // 0x08
};
// blz::function: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Callback_1410C2C40
{
    unsigned long long nValue;              // 0x00
    void* aStorage[4];                      // 0x08

    CallbackImpl_1410C2C40* Get() { return (*(unsigned char*)&nValue & 1) ? (CallbackImpl_1410C2C40*)(nValue & ~1ull) : (CallbackImpl_1410C2C40*)this; }
};

// A request under its number.
struct Request_1410C2C40
{
    char tTransfer[0x28];                   // 0x00
    Callback_1410C2C40 tDone;               // 0x28
    char tResponse[0x28];                   // 0x50
    void* hEasy;                            // 0x78
    char unk80[0x10];
    char tBody[8];                          // 0x90
};
struct RequestNode_1410C2C40 : RBNode_1407AFBB0
{
    unsigned int nKey;                      // 0x20
    Request_1410C2C40 tValue;               // 0x28
    unsigned int Key() const { return nKey; }
};
struct HandleNode_1410C2C40 : RBNode_1407AFBB0
{
    void* hKey;                             // 0x20
    void* Key() const { return hKey; }
};

struct Client_1410C2C40
{
    void* p00;                              // 0x00
    RBTree_1407AF620 tRequests;             // 0x08
    char unk30[0x60 - 0x30];
    RBTree_1407AF620 tByHandle;             // 0x60
    void* hMulti;                           // 0x88

    void Cancel(unsigned int nRequest);
};

template<class Node, class Key>
__forceinline RBNode_1407AFBB0* Find_1410C2C40(RBTree_1407AF620& tTree, Key k)
{
    RBNode_1407AFBB0* const pHead = (RBNode_1407AFBB0*)&tTree;
    RBNode_1407AFBB0* pBound = pHead;
    for (RBNode_1407AFBB0* p = tTree.pRoot; p;)
    {
        if (!(((Node*)p)->Key() < k))
        {
            pBound = p;
            p = p->pLeft;
        }
        else
            p = p->pRight;
    }
    if (pBound == pHead || k < ((Node*)pBound)->Key())
        return pHead;
    return pBound;
}

// Drops a request that is under way and tells whoever waits for it.
// 0x00000001410C2C40
void Client_1410C2C40::Cancel(unsigned int nRequest)
{
    RequestNode_1410C2C40* const pNode = (RequestNode_1410C2C40*)Find_1410C2C40<RequestNode_1410C2C40>(tRequests, nRequest);
    if (pNode != (void*)&tRequests)
    {
        Request_1410C2C40& t = pNode->tValue;
        RBNode_1407AFBB0* const pHandle = Find_1410C2C40<HandleNode_1410C2C40>(tByHandle, t.hEasy);
        if (pHandle != (void*)&tByHandle)
            sub_00000001407AF620(&tByHandle, pHandle);
        sub_0000000140AFD2C0(hMulti, t.hEasy);
        sub_00000001410C3500((Owner_1410C3500*)&t);
        if (t.tDone.Get())
        {
            const int nCode = 0x36B5;
            t.tDone.Get()->Invoke(nCode, t.tResponse, t.tBody);
        }
        sub_00000001410C3780((RBTree_1410C3780*)&tRequests, pNode);
    }
}

// iblis: std:c++17
struct Target_1410F8740;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0
struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};
struct Service_14123A930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
struct Array_1410F41A0;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0

struct Account_1410EF200
{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
};
struct Session_1410EF200
{
    char aUnknown000[0x148];
    Account_1410EF200* pAccount;            // 0x148
};
struct Context_1410EF200
{
    char aUnknown00[0xB8];
    Session_1410EF200* pSession;            // 0xB8
};

struct Message_00000001411C5AE0
{
    char aData[0x28];
};
struct Node_1410F1760
{
    Node_1410F1760* pNext;                  // 0x00
    Message_00000001411C5AE0 tKey;          // 0x08
    Message_00000001411C5AE0 tValue;        // 0x30
};
struct Map_1410F1760;
void sub_00000001410F1760(Map_1410F1760* pMap, const Message_00000001411C5AE0& tId);   // 0x00000001410F1760

struct Iterator_1410EF200
{
    Node_1410F1760* pNode;
    Node_1410F1760** ppBucket;
    Node_1410F1760** ppEnd;
    __forceinline Iterator_1410EF200(Node_1410F1760* p, Node_1410F1760** ppFirst, Node_1410F1760** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}
    __forceinline void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
};
struct Object_1410EF200
{
    void* pVtbl;                            // 0x00
    Context_1410EF200* pContext;            // 0x08
    char aUnknown10[0x28 - 0x10];
    unsigned long long nBucketCount;        // 0x28
    Node_1410F1760** ppBuckets;             // 0x30
    unsigned long long nSize;               // 0x38
    char aUnknown40[0xC0 - 0x40];
    char tPending[8];                       // 0xC0

    void Notify(unsigned long long nId)
    {
        const int nChannelId = pContext->pSession->pAccount->nChannelId;
        if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannelId))
        {
            if (Target_1410F8740* pTarget = pChannel->GetTarget())
                sub_000000014114D8B0(pTarget, nId, pTarget, nullptr);
        }
    }
    __forceinline Node_1410F1760* First()
    {
        if (ppBuckets)
        {
            Iterator_1410EF200 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
            if (!it.pNode)
                it.SkipEmpty();
            return it.pNode;
        }
        return nullptr;
    }
};

// Sends the two shutdown notices to the account's channel target, clears the pending list, then removes every entry.
// 0x00000001410EF200
void sub_00000001410EF200(Object_1410EF200* pThis)
{
    pThis->Notify(0x890ab85f80000001ull);
    pThis->Notify(0x890ab85f80000002ull);
    sub_00000001410F41A0(reinterpret_cast<Array_1410F41A0*>(pThis->tPending));
    while (pThis->nSize)
        sub_00000001410F1760(reinterpret_cast<Map_1410F1760*>(pThis), pThis->First()->tValue);
}

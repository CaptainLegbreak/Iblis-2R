// iblis: std:c++17
struct Target_1410743A0;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_00000001410C9270(Target_1410743A0* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x00000001410C9270
struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};
struct Service_1411B60C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
struct Array_14106FEC0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0

struct Account_14106AF20
{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
};
struct Session_14106AF20
{
    char aUnknown000[0x148];
    Account_14106AF20* pAccount;            // 0x148
};
struct Context_14106AF20
{
    char aUnknown00[0xB8];
    Session_14106AF20* pSession;            // 0xB8
};

struct Message_0000000141141380
{
    char aData[0x28];
};
struct Node_14106D480
{
    Node_14106D480* pNext;                  // 0x00
    Message_0000000141141380 tKey;          // 0x08
    Message_0000000141141380 tValue;        // 0x30
};
struct Map_14106D480;
void sub_000000014106D480(Map_14106D480* pMap, const Message_0000000141141380& tId);   // 0x000000014106D480

struct Iterator_14106AF20
{
    Node_14106D480* pNode;
    Node_14106D480** ppBucket;
    Node_14106D480** ppEnd;
    __forceinline Iterator_14106AF20(Node_14106D480* p, Node_14106D480** ppFirst, Node_14106D480** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}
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
struct Object_14106AF20
{
    void* pVtbl;                            // 0x00
    Context_14106AF20* pContext;            // 0x08
    char aUnknown10[0x28 - 0x10];
    unsigned long long nBucketCount;        // 0x28
    Node_14106D480** ppBuckets;             // 0x30
    unsigned long long nSize;               // 0x38
    char aUnknown40[0xC0 - 0x40];
    char tPending[8];                       // 0xC0

    void Notify(unsigned long long nId)
    {
        const int nChannelId = pContext->pSession->pAccount->nChannelId;
        if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannelId))
        {
            if (Target_1410743A0* pTarget = pChannel->GetTarget())
                sub_00000001410C9270(pTarget, nId, pTarget, nullptr);
        }
    }
    __forceinline Node_14106D480* First()
    {
        if (ppBuckets)
        {
            Iterator_14106AF20 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
            if (!it.pNode)
                it.SkipEmpty();
            return it.pNode;
        }
        return nullptr;
    }
};

// Sends the two shutdown notices to the account's channel target, clears the pending list, then removes every entry.
// 0x000000014106AF20
void sub_000000014106AF20(Object_14106AF20* pThis)
{
    pThis->Notify(0x890ab85f80000001ull);
    pThis->Notify(0x890ab85f80000002ull);
    sub_000000014106FEC0(reinterpret_cast<Array_14106FEC0*>(pThis->tPending));
    while (pThis->nSize)
        sub_000000014106D480(reinterpret_cast<Map_14106D480*>(pThis), pThis->First()->tValue);
}

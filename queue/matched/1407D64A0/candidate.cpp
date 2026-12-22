// The listener a node holds: inline, or through a pointer when bit 0 is set.
struct Listener_1407D64A0
{
    virtual void Slot0();
    virtual void Notify(void* pEvent);
};

struct Holder_1407D64A0
{
    union
    {
        unsigned long long nValue;          // tagged: bit 0 means a pointer to the listener
        unsigned char bIndirect : 1;
    };

    __forceinline Listener_1407D64A0* Get()
    {
        if (bIndirect)
            return (Listener_1407D64A0*)(nValue & ~1ull);
        return (Listener_1407D64A0*)this;
    }
};

struct Node_1407D64A0
{
    Node_1407D64A0* pNext;                  // 0x00
    char unk0x08[0xD8 - 0x08];
    Holder_1407D64A0 tListener;             // 0xD8
};

// The listener table: a chained hash map.
struct Map_1407D64A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1407D64A0** pBuckets;              // 0x08
};
extern char g_0000000141D0B238[];   // 0x0000000141D0B238

inline Node_1407D64A0* FirstIn_1407D64A0(Node_1407D64A0* pNode, Node_1407D64A0**& pBucket, Node_1407D64A0** pEnd)
{
    if (!pNode)
    {
        ++pBucket;
        if (pBucket >= pEnd)
            return nullptr;
        do
        {
            pNode = *pBucket;
            if (pNode)
                break;
            ++pBucket;
        } while (pBucket < pEnd);
    }
    return pNode;
}

struct Iterator_1407D64A0
{
    Node_1407D64A0* pNode;
    Node_1407D64A0** pBucket;
    Node_1407D64A0** pEnd;

    void SkipEmpty()
    {
        if (!pNode)
        {
            Node_1407D64A0** p = pBucket + 1;
            for (; p < pEnd; ++p)
            {
                pNode = *p;
                if (pNode)
                    break;
            }
            pBucket = p;
        }
    }
};

struct Source_1407D64A0
{
    char unk0x000[0x190];
    char tEvent[1];                         // 0x190

    void sub_00000001407D64A0();
};

// Passes this object's event at +0x190 to every registered listener.
// 0x00000001407D64A0
void Source_1407D64A0::sub_00000001407D64A0()
{
    Map_1407D64A0* pMap = reinterpret_cast<Map_1407D64A0*>(g_0000000141D0B238);
    Node_1407D64A0** pBucket = pMap->pBuckets;
    if (!pBucket)
        return;
    Node_1407D64A0** pEnd = pBucket + pMap->nBuckets;
    Iterator_1407D64A0 it = { *pBucket, pBucket, pEnd };
    it.SkipEmpty();
    pBucket = it.pBucket;
    for (Node_1407D64A0* pNode = it.pNode; pNode;
         pNode = FirstIn_1407D64A0(pNode ? pNode->pNext : nullptr, pBucket, pEnd))
    {
        if (Listener_1407D64A0* pListener = pNode->tListener.Get())
            pNode->tListener.Get()->Notify(tEvent);
    }
}

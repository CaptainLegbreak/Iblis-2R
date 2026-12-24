// The listener a node holds: inline, or through a pointer when bit 0 is set.
struct Listener_140765380
{
    virtual void Slot0();
    virtual void Notify(void* pEvent);
};

struct Holder_140765380
{
    union
    {
        unsigned long long nValue;          // tagged: bit 0 means a pointer to the listener
        unsigned char bIndirect : 1;
    };

    __forceinline Listener_140765380* Get()
    {
        if (bIndirect)
            return (Listener_140765380*)(nValue & ~1ull);
        return (Listener_140765380*)this;
    }
};

struct Node_140765380
{
    Node_140765380* pNext;                  // 0x00
    char unk0x08[0xD8 - 0x08];
    Holder_140765380 tListener;             // 0xD8
};

// The listener table: a chained hash map.
struct Map_140765380
{
    unsigned long long nBuckets;            // 0x00
    Node_140765380** pBuckets;              // 0x08
};
extern char g_0000000141C1C018[];   // 0x0000000141C1C018

inline Node_140765380* FirstIn_140765380(Node_140765380* pNode, Node_140765380**& pBucket, Node_140765380** pEnd)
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

struct Iterator_140765380
{
    Node_140765380* pNode;
    Node_140765380** pBucket;
    Node_140765380** pEnd;

    void SkipEmpty()
    {
        if (!pNode)
        {
            Node_140765380** p = pBucket + 1;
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

struct Source_140765380
{
    char unk0x000[0x190];
    char tEvent[1];                         // 0x190

    void sub_0000000140765380();
};

// Passes this object's event at +0x190 to every registered listener.
// 0x0000000140765380
void Source_140765380::sub_0000000140765380()
{
    Map_140765380* pMap = reinterpret_cast<Map_140765380*>(g_0000000141C1C018);
    Node_140765380** pBucket = pMap->pBuckets;
    if (!pBucket)
        return;
    Node_140765380** pEnd = pBucket + pMap->nBuckets;
    Iterator_140765380 it = { *pBucket, pBucket, pEnd };
    it.SkipEmpty();
    pBucket = it.pBucket;
    for (Node_140765380* pNode = it.pNode; pNode;
         pNode = FirstIn_140765380(pNode ? pNode->pNext : nullptr, pBucket, pEnd))
    {
        if (Listener_140765380* pListener = pNode->tListener.Get())
            pNode->tListener.Get()->Notify(tEvent);
    }
}

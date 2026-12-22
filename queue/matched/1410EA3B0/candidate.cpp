struct Value_1410EA3B0
{
    char aUnknown00[0x50];
    int nId;                                // 0x50
    char aUnknown54[0x9C];
    bool bKeep;                             // 0xF0
};

struct Listener_1410EA3B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void OnRemove(int nId);
};
extern Listener_1410EA3B0* g_0000000141EBC390;   // 0x0000000141EBC390
// iblis: differs this unit's own view of the types; same registers and sizes

struct Node_1410EA3B0
{
    Node_1410EA3B0* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Value_1410EA3B0* pValue;                // 0x10
};

struct Map_1410EA3B0
{
    char aUnknown00[0x28];
    unsigned long long nBuckets;            // 0x28
    Node_1410EA3B0** pBuckets;              // 0x30
};

inline Node_1410EA3B0* FirstIn_1410EA3B0(Node_1410EA3B0* pNode, Node_1410EA3B0**& pBucket, Node_1410EA3B0** pEnd)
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

struct Iterator_1410EA3B0
{
    Node_1410EA3B0* pNode;
    Node_1410EA3B0** pBucket;
    Node_1410EA3B0** pEnd;

    void SkipEmpty()
    {
        if (!pNode)
        {
            for (++pBucket; pBucket < pEnd; ++pBucket)
            {
                pNode = *pBucket;
                if (pNode)
                    break;
            }
        }
    }
};

void sub_00000001410EA480(Map_1410EA3B0* pMap);   // 0x00000001410EA480
// iblis: differs this unit's own view of the types; same registers and sizes

inline void NotifyAll_1410EA3B0(Map_1410EA3B0* pMap)
{
    Node_1410EA3B0** pBucket = pMap->pBuckets;
    if (!pBucket)
        return;
    Node_1410EA3B0** pEnd = pBucket + pMap->nBuckets;
    Iterator_1410EA3B0 it = { *pBucket, pBucket, pEnd };
    it.SkipEmpty();
    pBucket = it.pBucket;
    for (Node_1410EA3B0* pNode = it.pNode; pNode;
         pNode = FirstIn_1410EA3B0(pNode->pNext, pBucket, pEnd))
    {
        Value_1410EA3B0* pValue = pNode->pValue;
        if (!pValue->bKeep && g_0000000141EBC390)
            g_0000000141EBC390->OnRemove(pValue->nId);
    }
}

// Tells the listener that every value which isn't kept goes away, then clears the map.
// 0x00000001410EA3B0
void sub_00000001410EA3B0(Map_1410EA3B0* pMap)
{
    NotifyAll_1410EA3B0(pMap);
    sub_00000001410EA480(pMap);
}

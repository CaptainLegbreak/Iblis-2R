// Returns the lowest value (at most 3) that the handlers in the global table report through their second
// virtual function; entries without a handler are skipped.
struct Handler_1407C5B00
{
    virtual void Slot00();
    virtual int GetLevel();                     // 0x08
};

struct Holder_1407C5B00
{
    unsigned long long nStorage;

    Handler_1407C5B00* Get()
    {
        if (*(unsigned char*)&nStorage & 1)
            return (Handler_1407C5B00*)(nStorage & ~1ull);
        return (Handler_1407C5B00*)&nStorage;
    }
};

struct Node_1407C5B00
{
    Node_1407C5B00* pNext;                      // 0x000
    char aUnk008[0x150 - 0x08];
    Holder_1407C5B00 tHandler;                  // 0x150
};

struct Iterator_1407C5B00
{
    Node_1407C5B00** ppBucket;
    Node_1407C5B00** ppEnd;
    Node_1407C5B00* pNode;

    void SkipEmpty()
    {
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
    Node_1407C5B00& operator*() const { return *pNode; }
    Iterator_1407C5B00& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        SkipEmpty();
        return *this;
    }
    bool operator!=(const Iterator_1407C5B00& tOther) const { return pNode != tOther.pNode; }
};

struct Table_1407C5B00
{
    unsigned long long nBuckets;                // 0x00
    Node_1407C5B00** ppBuckets;                 // 0x08

    Iterator_1407C5B00 begin()
    {
        Iterator_1407C5B00 it = { ppBuckets, ppBuckets + nBuckets, *ppBuckets };
        it.SkipEmpty();
        return it;
    }
    Iterator_1407C5B00 end()
    {
        Iterator_1407C5B00 it = { ppBuckets + nBuckets, ppBuckets + nBuckets, nullptr };
        return it;
    }
};

extern Table_1407C5B00 g_0000000141D0B238;   // 0x0000000141D0B238

// 0x00000001407C5B00
int sub_00000001407C5B00()
{
    int nLevel = 3;
    if (g_0000000141D0B238.ppBuckets)
    {
        for (Node_1407C5B00& tNode : g_0000000141D0B238)
        {
            if (tNode.tHandler.Get())
            {
                int nValue = tNode.tHandler.Get()->GetLevel();
                nLevel = nLevel < nValue ? nLevel : nValue;
            }
        }
    }
    return nLevel;
}

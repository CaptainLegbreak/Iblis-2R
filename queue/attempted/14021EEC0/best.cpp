struct Object_14021EEC0
{
    char unk0x00[0x18];
    int nState;                             // 0x18
    char unk0x1C[0x4A - 0x1C];
    bool bFlag;                             // 0x4A
};

struct Node_14021EEC0
{
    Node_14021EEC0* pNext;                  // 0x00
    void* pKey;                             // 0x08
    Object_14021EEC0* pValue;               // 0x10
};

struct Iterator_14021EEC0
{
    Node_14021EEC0* pNode;
    Node_14021EEC0** ppBucket;
    Node_14021EEC0** ppEnd;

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

    Iterator_14021EEC0& operator++()
    {
        pNode = pNode->pNext;
        if (!pNode)
        {
            while (++ppBucket < ppEnd)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
        return *this;
    }

    bool operator!=(const Iterator_14021EEC0& other) const { return pNode != other.pNode; }
    Object_14021EEC0* operator*() const { return pNode->pValue; }
};

struct Group_14021EEC0
{
    char unk0x00[0x40];
    unsigned long long nBuckets;            // 0x40
    Node_14021EEC0** ppBuckets;             // 0x48
    char unk0x50[0x1C8 - 0x50];

    Iterator_14021EEC0 begin()
    {
        Iterator_14021EEC0 it;
        it.pNode = nullptr;
        it.ppBucket = ppBuckets;
        it.ppEnd = ppBuckets;
        if (ppBuckets)
        {
            it.ppEnd = ppBuckets + nBuckets;
            it.pNode = *ppBuckets;
            it.SkipEmpty();
        }
        return it;
    }

    Iterator_14021EEC0 end()
    {
        Iterator_14021EEC0 it;
        it.pNode = nullptr;
        it.ppBucket = nullptr;
        it.ppEnd = nullptr;
        return it;
    }
};

// Returns true when the group's map holds an object in state 2 with its flag at +0x4A set.
// 0x000000014021EEC0
bool sub_000000014021EEC0(Group_14021EEC0* pGroups, unsigned int nGroup)
{
    for (Object_14021EEC0* pObject : pGroups[nGroup])
    {
        if (pObject->nState == 2 && pObject->bFlag)
            return true;
    }
    return false;
}

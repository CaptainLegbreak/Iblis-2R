// An enum value and its name, as handed to callers.
struct Element_140150620
{
    const char* szName;                 // 0x00
    int nValue;                         // 0x08
};

struct Array_140150620;
void sub_0000000140150620(Array_140150620* pThis, unsigned long long nRequired);   // 0x0000000140150620

struct Array_140150620
{
    Element_140150620* pData;           // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bNotOwned : 1;

    // The element may live in this array: it is found again by index after the storage grows.
    void PushBack(const Element_140150620& tElement)
    {
        unsigned long long nIndex = &tElement - pData;
        unsigned long long nOld = nCount;
        unsigned long long nMax = nCapacity;
        if (nOld == nMax)
            sub_0000000140150620(this, nMax + 1);
        if (nIndex < nCount)
            pData[nCount] = pData[nIndex];
        else
            pData[nCount] = tElement;
        ++nCount;
    }
};

struct Node_1406A2020
{
    Node_1406A2020* pNext;              // 0x00
    const char* szName;                 // 0x08
    char aKey10[0x20];
    int nValue;                         // 0x30
};

struct NameMap_140666760
{
    unsigned long long nBucketCount;    // 0x00
    Node_1406A2020** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10
};
NameMap_140666760* sub_0000000140185DE0();   // 0x0000000140185DE0

// Walks every node of a map (the iterator of the verified 0x14013FFA0).
struct Iterator_1406A2020
{
    Node_1406A2020* pNode;              // 0x00
    Node_1406A2020** ppBucket;          // 0x08
    Node_1406A2020** ppEnd;             // 0x10

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1406A2020& operator++()
    {
        if (pNode > (Node_1406A2020*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
    bool operator!=(const Iterator_1406A2020& other) const { return pNode != other.pNode; }
};

struct EnumType_1406A2020
{
    void GetValues(Array_140150620* pValues);
};

// Appends every value of the enum with its name.
// 0x00000001406A2020
void EnumType_1406A2020::GetValues(Array_140150620* pValues)
{
    sub_0000000140150620(pValues, sub_0000000140185DE0()->nCount + pValues->nCount);
    NameMap_140666760* pMap = sub_0000000140185DE0();
    if (pMap->ppBuckets)
    {
        Iterator_1406A2020 it;
        it.pNode = *pMap->ppBuckets;
        it.ppBucket = pMap->ppBuckets;
        it.ppEnd = pMap->ppBuckets + pMap->nBucketCount;
        if (it.pNode <= (Node_1406A2020*)0)
            it.SkipEmpty();
        for (; it.pNode; ++it)
        {
            Element_140150620 tElement;
            tElement.szName = it.pNode->szName;
            tElement.nValue = it.pNode->nValue;
            pValues->PushBack(tElement);
        }
    }
}

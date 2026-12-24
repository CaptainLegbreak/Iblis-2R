// An enum value and its name, as handed to callers.
struct Element_1401254E0
{
    const char* szName;                 // 0x00
    int nValue;                         // 0x08
};

struct Array_1401254E0;
void sub_00000001401254E0(Array_1401254E0* pThis, unsigned long long nRequired);   // 0x00000001401254E0

struct Array_1401254E0
{
    Element_1401254E0* pData;           // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bNotOwned : 1;

    // The element may live in this array: it is found again by index after the storage grows.
    void PushBack(const Element_1401254E0& tElement)
    {
        unsigned long long nIndex = &tElement - pData;
        unsigned long long nOld = nCount;
        unsigned long long nMax = nCapacity;
        if (nOld == nMax)
            sub_00000001401254E0(this, nMax + 1);
        if (nIndex < nCount)
            pData[nCount] = pData[nIndex];
        else
            pData[nCount] = tElement;
        ++nCount;
    }
};

struct Node_140635A20
{
    Node_140635A20* pNext;              // 0x00
    const char* szName;                 // 0x08
    char aKey10[0x20];
    int nValue;                         // 0x30
};

struct Map_140627DD0
{
    unsigned long long nBucketCount;    // 0x00
    Node_140635A20** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10
};
Map_140627DD0* sub_0000000140627DD0();   // 0x0000000140627DD0

// Walks every node of a map (the iterator of the verified 0x14011AB80).
struct Iterator_140635A20
{
    Node_140635A20* pNode;              // 0x00
    Node_140635A20** ppBucket;          // 0x08
    Node_140635A20** ppEnd;             // 0x10

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_140635A20& operator++()
    {
        if (pNode > (Node_140635A20*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
    bool operator!=(const Iterator_140635A20& other) const { return pNode != other.pNode; }
};

struct EnumType_140635A20
{
    void GetValues(Array_1401254E0* pValues);
};

// Appends every value of the enum with its name.
// 0x0000000140635A20
void EnumType_140635A20::GetValues(Array_1401254E0* pValues)
{
    sub_00000001401254E0(pValues, sub_0000000140627DD0()->nCount + pValues->nCount);
    Map_140627DD0* pMap = sub_0000000140627DD0();
    if (pMap->ppBuckets)
    {
        Iterator_140635A20 it;
        it.pNode = *pMap->ppBuckets;
        it.ppBucket = pMap->ppBuckets;
        it.ppEnd = pMap->ppBuckets + pMap->nBucketCount;
        if (it.pNode <= (Node_140635A20*)0)
            it.SkipEmpty();
        for (; it.pNode; ++it)
        {
            Element_1401254E0 tElement;
            tElement.szName = it.pNode->szName;
            tElement.nValue = it.pNode->nValue;
            pValues->PushBack(tElement);
        }
    }
}

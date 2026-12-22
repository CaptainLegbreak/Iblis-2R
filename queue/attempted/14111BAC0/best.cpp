struct Node_14111BAC0
{
    Node_14111BAC0* pNext;           // 0x00
    void* p08;                       // 0x08
    void* pValue;                    // 0x10
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14111BAC0
{
    Node_14111BAC0* pNode;
    Node_14111BAC0** ppBucket;
    Node_14111BAC0** ppEnd;

    Iterator_14111BAC0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
        return *this;
    }
};

struct HashMap_14111BAC0
{
    unsigned long long nBuckets;     // 0x00
    Node_14111BAC0** ppBuckets;      // 0x08

    Iterator_14111BAC0 Begin()
    {
        Iterator_14111BAC0 tIt;
        tIt.ppBucket = ppBuckets;
        tIt.ppEnd = ppBuckets + nBuckets;
        tIt.pNode = *ppBuckets;
        if (!tIt.pNode)
            ++tIt;
        return tIt;
    }
};

struct Source_14111BAC0;
HashMap_14111BAC0* sub_0000000141119120(Source_14111BAC0* pSource, unsigned int nKey);   // 0x0000000141119120
struct Target_14111BAC0;
void sub_0000000141119850(Target_14111BAC0* pTarget, void* pValue);   // 0x0000000141119850

struct Config_14111BAC0
{
    char unk000[0x2C0];
    unsigned int nKey;               // 0x2C0
};

struct Visitor_14111BAC0
{
    char unk00[8];
    Config_14111BAC0* pConfig;       // 0x08
    Target_14111BAC0* pTarget;       // 0x10

    void Visit(Source_14111BAC0* pSource);
};

// Hands every value in the source's map for this key to the target.
// 0x000000014111BAC0
void Visitor_14111BAC0::Visit(Source_14111BAC0* pSource)
{
    HashMap_14111BAC0* pMap = sub_0000000141119120(pSource, pConfig->nKey);
    if (!pMap || !pMap->ppBuckets)
        return;
    for (Iterator_14111BAC0 tIt = pMap->Begin(); tIt.pNode; ++tIt)
        sub_0000000141119850(pTarget, tIt.pNode->pValue);
}

void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_1414DF500
{
    virtual void Destroy(bool bFree) = 0;
    virtual void Invoke(void* pFirst, void* pSecond, bool&& bFlag) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1414DF500
{
    unsigned long long aWords[2];

    Function_1414DF500(const Function_1414DF500& tOther)
    {
        aWords[0] = 1;
        sub_00000001400781C0(aWords, tOther.aWords);
    }
    Callable_1414DF500* Target() const
    {
        return ((Tagged14005F1C0*)this)->bHeap ? (Callable_1414DF500*)(aWords[0] & ~1ull) : (Callable_1414DF500*)this;
    }
    ~Function_1414DF500()
    {
        Callable_1414DF500* pTarget = Target();
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    void operator()(void* pFirst, void* pSecond, bool bFlag) const
    {
        Target()->Invoke(pFirst, pSecond, static_cast<bool&&>(bFlag));
    }
};

struct Node_1414DF500
{
    Node_1414DF500* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Function_1414DF500 tValue;              // 0x10
};

struct Entry_1414DF500
{
    unsigned long long nKey;
    Function_1414DF500 tValue;
};

struct Table_1414DF500
{
    char pad0[0x38];
    unsigned long long nBucketCount;        // 0x38
    Node_1414DF500** ppBuckets;             // 0x40

    struct Iterator
    {
        Node_1414DF500** ppBucket;
        Node_1414DF500** ppEnd;
        Node_1414DF500* pNode;

        void SkipEmpty()
        {
            while (!pNode && ++ppBucket < ppEnd)
                pNode = *ppBucket;
        }
    };
};

// Calls every registered callback with the two arguments and the flag.
// 0x00000001414DF500
void sub_00000001414DF500(Table_1414DF500* pTable, void* pFirst, void* pSecond, bool bFlag)
{
    Node_1414DF500** ppBucket = pTable->ppBuckets;
    if (!ppBucket)
        return;
    Node_1414DF500** ppEnd = ppBucket + pTable->nBucketCount;
    Node_1414DF500* pNode = *ppBucket;
    if (!pNode)
    {
        while (++ppBucket < ppEnd)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    while (pNode)
    {
        Entry_1414DF500 tEntry = { pNode->nKey, pNode->tValue };
        tEntry.tValue(pFirst, pSecond, bFlag);
        if (pNode)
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
    }
}

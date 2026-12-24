struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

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
    unsigned long long nWord;
    unsigned long long nCapture;
    char aStorage[0x18];

    Function_1414DF500(const Function_1414DF500& tOther)
    {
        nWord = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
    }
    ~Function_1414DF500()
    {
        Callable_1414DF500* pTarget = (nWord & 1) ? (Callable_1414DF500*)(nWord & ~1ull) : (Callable_1414DF500*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    void Call(void*& pFirst, void*& pSecond, bool& b) const
    {
        Callable_1414DF500* pTarget = (nWord & 1) ? (Callable_1414DF500*)(nWord & ~1ull) : (Callable_1414DF500*)this;
        bool bCopy = b;
        pTarget->Invoke(pFirst, pSecond, static_cast<bool&&>(bCopy));
    }
    void Call2(void* pFirst, void* pSecond, bool b) const
    {
        Callable_1414DF500* pTarget = Get();
        pTarget->Invoke(pFirst, pSecond, static_cast<bool&&>(b));
    }
    void Call3(void* const& pFirst, void* const& pSecond, bool b) const
    {
        Get()->Invoke(pFirst, pSecond, static_cast<bool&&>(b));
    }
    Callable_1414DF500* Get() const { return (nWord & 1) ? (Callable_1414DF500*)(nWord & ~1ull) : (Callable_1414DF500*)this; }
    void operator()(void* pFirst, void* pSecond, bool bFlag) const
    {
        Callable_1414DF500* pTarget = (nWord & 1) ? (Callable_1414DF500*)(nWord & ~1ull) : (Callable_1414DF500*)this;
        pTarget->Invoke(pFirst, pSecond, static_cast<bool&&>(bFlag));
    }
};

struct H { void* p; operator void*() const { return p; } };
struct B { bool b; operator bool() const { return b; } };

struct Entry_1414DF500
{
    unsigned long long nKey;                // 0x00
    Function_1414DF500 tValue;              // 0x08
};

struct Node_1414DF500
{
    Node_1414DF500* pNext;                  // 0x00
    Entry_1414DF500 tEntry;                 // 0x08
};

struct Iterator_1414DF500
{
    Node_1414DF500* pNode;
    Node_1414DF500** ppBucket;
    Node_1414DF500** ppEnd;

    bool IsValid() const { return pNode != nullptr; }
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode > (Node_1414DF500*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1414DF500*)0)
            SkipEmpty();
    }
};

struct Table_1414DF500
{
    char pad0[0x38];
    unsigned long long nBucketCount;        // 0x38
    Node_1414DF500** ppBuckets;             // 0x40
    void sub_00000001414DF500(void* pFirst, void* pSecond, bool bFlag);
};

// Calls every registered callback with the two arguments and the flag.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x00000001414DF500
void sub_00000001414DF500(Table_1414DF500* pTable, void* pFirst, void* pSecond, bool bFlag)
{
    ParamHold<Table_1414DF500*> t_pTable(pTable);
    
    
    if (!t_pTable.v->ppBuckets)
        return;
    
    Iterator_1414DF500 it;
    it.pNode = *t_pTable.v->ppBuckets;
    it.ppBucket = t_pTable.v->ppBuckets;
    it.ppEnd = t_pTable.v->ppBuckets + t_pTable.v->nBucketCount;
    if (!(it.pNode > (Node_1414DF500*)0))
        it.SkipEmpty();
    for (; it.pNode; it.Next())
    {
        Entry_1414DF500 tEntry = it.pNode->tEntry;
        tEntry.tValue(pFirst, pSecond, bFlag);
    }
}

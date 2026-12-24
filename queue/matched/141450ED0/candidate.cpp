struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_141450ED0
{
    virtual void Destroy(bool bFree) = 0;
    virtual void Invoke(void* pFirst, void* pSecond, bool&& bFlag) = 0;
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141450ED0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    char aStorage[0x18];

    Function_141450ED0(const Function_141450ED0& tOther)
    {
        nWord = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
    }
    ~Function_141450ED0()
    {
        Callable_141450ED0* pTarget = (nWord & 1) ? (Callable_141450ED0*)(nWord & ~1ull) : (Callable_141450ED0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    void Call(void*& pFirst, void*& pSecond, bool& b) const
    {
        Callable_141450ED0* pTarget = (nWord & 1) ? (Callable_141450ED0*)(nWord & ~1ull) : (Callable_141450ED0*)this;
        bool bCopy = b;
        pTarget->Invoke(pFirst, pSecond, static_cast<bool&&>(bCopy));
    }
    void Call2(void* pFirst, void* pSecond, bool b) const
    {
        Callable_141450ED0* pTarget = Get();
        pTarget->Invoke(pFirst, pSecond, static_cast<bool&&>(b));
    }
    void Call3(void* const& pFirst, void* const& pSecond, bool b) const
    {
        Get()->Invoke(pFirst, pSecond, static_cast<bool&&>(b));
    }
    Callable_141450ED0* Get() const { return (nWord & 1) ? (Callable_141450ED0*)(nWord & ~1ull) : (Callable_141450ED0*)this; }
    void operator()(void* pFirst, void* pSecond, bool bFlag) const
    {
        Callable_141450ED0* pTarget = (nWord & 1) ? (Callable_141450ED0*)(nWord & ~1ull) : (Callable_141450ED0*)this;
        pTarget->Invoke(pFirst, pSecond, static_cast<bool&&>(bFlag));
    }
};

struct H { void* p; operator void*() const { return p; } };
struct B { bool b; operator bool() const { return b; } };

struct Entry_141450ED0
{
    unsigned long long nKey;                // 0x00
    Function_141450ED0 tValue;              // 0x08
};

struct Node_141450ED0
{
    Node_141450ED0* pNext;                  // 0x00
    Entry_141450ED0 tEntry;                 // 0x08
};

struct Iterator_141450ED0
{
    Node_141450ED0* pNode;
    Node_141450ED0** ppBucket;
    Node_141450ED0** ppEnd;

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
        if (pNode > (Node_141450ED0*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_141450ED0*)0)
            SkipEmpty();
    }
};

struct Table_141450ED0
{
    char pad0[0x38];
    unsigned long long nBucketCount;        // 0x38
    Node_141450ED0** ppBuckets;             // 0x40
    void sub_0000000141450ED0(void* pFirst, void* pSecond, bool bFlag);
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

// 0x0000000141450ED0
void sub_0000000141450ED0(Table_141450ED0* pTable, void* pFirst, void* pSecond, bool bFlag)
{
    ParamHold<Table_141450ED0*> t_pTable(pTable);
    
    
    if (!t_pTable.v->ppBuckets)
        return;
    
    Iterator_141450ED0 it;
    it.pNode = *t_pTable.v->ppBuckets;
    it.ppBucket = t_pTable.v->ppBuckets;
    it.ppEnd = t_pTable.v->ppBuckets + t_pTable.v->nBucketCount;
    if (!(it.pNode > (Node_141450ED0*)0))
        it.SkipEmpty();
    for (; it.pNode; it.Next())
    {
        Entry_141450ED0 tEntry = it.pNode->tEntry;
        tEntry.tValue(pFirst, pSecond, bFlag);
    }
}

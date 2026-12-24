// Calls a function with every key of the global map.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Handler_1402E7970
{
    virtual void Destroy(int nFlags);
    virtual void Call(const int& nKey);
};
struct Function_1402E7970
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08: the inline object

    Function_1402E7970(const Function_1402E7970& tOther)
    {
        nTag = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
    }
    Function_1402E7970(Function_1402E7970&& tOther)
    {
        nTag = 1;
        sub_000000014007FF80(&nTag, &tOther.nTag);
    }
    __forceinline Handler_1402E7970* Get() { return (*(const unsigned char*)&nTag & 1) ? (Handler_1402E7970*)(nTag & ~1ULL) : (Handler_1402E7970*)this; }
    __forceinline ~Function_1402E7970()
    {
        Handler_1402E7970* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline void operator()(int nKey) { Get()->Call(nKey); }
};

struct Node
{
    Node* next;                             // 0x00
    unsigned key;                           // 0x08
};
extern unsigned long long g_0000000141901180;   // 0x0000000141901180
extern Node** g_0000000141901188;   // 0x0000000141901188

struct Iterator_1402E7970
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    __forceinline Iterator_1402E7970(Node* pNode_, Node** ppBucket_, Node** ppEnd_) : pNode(pNode_), ppBucket(ppBucket_), ppEnd(ppEnd_) {}
    __forceinline void Skip()
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop, it only settles registers or operand order (ordinary forms were tried first)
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
    __forceinline int operator*() const { return pNode->key; }
    __forceinline Iterator_1402E7970& operator++() { pNode = pNode->next; Skip(); return *this; }
    __forceinline bool operator!=(const Iterator_1402E7970& t) const { return pNode != t.pNode; }
};
static __forceinline Iterator_1402E7970 Begin()
{
    Node** const ppBuckets = g_0000000141901188;
    Node** const ppEnd = ppBuckets + g_0000000141901180;
    if (ppBuckets)
    {
        Iterator_1402E7970 tAt(*ppBuckets, ppBuckets, ppEnd);
        tAt.Skip();
        return tAt;
    }
    return Iterator_1402E7970(0, ppEnd, ppEnd);
}
static __forceinline Iterator_1402E7970 End()
{
    Node** const ppEnd = g_0000000141901188 + g_0000000141901180;
    return Iterator_1402E7970(0, ppEnd, ppEnd);
}
template <class I, class F> static __forceinline F ForEachFrom(I tAt, F& tFunction)
{
    for (; tAt.pNode; ++tAt)
        tFunction(*tAt);
    return static_cast<F&&>(tFunction);
}

template <class F> static __forceinline F ForEach(F tFunction)
{
    return ForEachFrom<Iterator_1402E7970, F>(Begin(), tFunction);
}

// 0x00000001402E7970
void sub_00000001402E7970(const Function_1402E7970& tFunction)
{
    ForEach<Function_1402E7970>(tFunction);
}

// Calls a function with every key of the global map.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Handler_140330BB0
{
    virtual void Destroy(int nFlags);
    virtual void Call(const int& nKey);
};
struct Function_140330BB0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08: the inline object

    Function_140330BB0(const Function_140330BB0& tOther)
    {
        nTag = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
    }
    Function_140330BB0(Function_140330BB0&& tOther)
    {
        nTag = 1;
        sub_000000014008F8C0(&nTag, &tOther.nTag);
    }
    __forceinline Handler_140330BB0* Get() { return (*(const unsigned char*)&nTag & 1) ? (Handler_140330BB0*)(nTag & ~1ULL) : (Handler_140330BB0*)this; }
    __forceinline ~Function_140330BB0()
    {
        Handler_140330BB0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline void operator()(int nKey) { Get()->Call(nKey); }
};

struct Node
{
    Node* next;                             // 0x00
    unsigned key;                           // 0x08
};
extern unsigned long long g_00000001419F01F0;   // 0x00000001419F01F0
extern Node** g_00000001419F01F8;   // 0x00000001419F01F8

struct Iterator_140330BB0
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    __forceinline Iterator_140330BB0(Node* pNode_, Node** ppBucket_, Node** ppEnd_) : pNode(pNode_), ppBucket(ppBucket_), ppEnd(ppEnd_) {}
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
    __forceinline Iterator_140330BB0& operator++() { pNode = pNode->next; Skip(); return *this; }
    __forceinline bool operator!=(const Iterator_140330BB0& t) const { return pNode != t.pNode; }
};
static __forceinline Iterator_140330BB0 Begin()
{
    Node** const ppBuckets = g_00000001419F01F8;
    Node** const ppEnd = ppBuckets + g_00000001419F01F0;
    if (ppBuckets)
    {
        Iterator_140330BB0 tAt(*ppBuckets, ppBuckets, ppEnd);
        tAt.Skip();
        return tAt;
    }
    return Iterator_140330BB0(0, ppEnd, ppEnd);
}
static __forceinline Iterator_140330BB0 End()
{
    Node** const ppEnd = g_00000001419F01F8 + g_00000001419F01F0;
    return Iterator_140330BB0(0, ppEnd, ppEnd);
}
template <class I, class F> static __forceinline F ForEachFrom(I tAt, F& tFunction)
{
    for (; tAt.pNode; ++tAt)
        tFunction(*tAt);
    return static_cast<F&&>(tFunction);
}

template <class F> static __forceinline F ForEach(F tFunction)
{
    return ForEachFrom<Iterator_140330BB0, F>(Begin(), tFunction);
}

// 0x0000000140330BB0
void sub_0000000140330BB0(const Function_140330BB0& tFunction)
{
    ForEach<Function_140330BB0>(tFunction);
}

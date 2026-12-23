struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// Blizzard's string: text, length, capacity (top bit: the text is in the local buffer), local buffer.
struct Text_141376990
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141376990(const Text_141376990& tOther) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), tOther.pData, tOther.nSize); }
    __forceinline ~Text_141376990()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Key_141376990
{
    Text_141376990 tName;                   // 0x00
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    __forceinline Key_141376990(const Key_141376990&) = default;
    __forceinline ~Key_141376990() {}
};
struct Value_141376990
{
    Text_141376990 tName;                   // 0x00
    void* p28;                              // 0x28
    void* pOwner;                           // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
    Text_141376990 tLast;                   // 0x48
    bool b70;                               // 0x70
    __forceinline Value_141376990(const Value_141376990&) = default;
    __forceinline ~Value_141376990() {}
};
struct Pair_141376990
{
    Key_141376990 tKey;                     // 0x00
    Value_141376990 tValue;                 // 0x38
    __forceinline Pair_141376990(const Pair_141376990&) = default;
    __forceinline ~Pair_141376990() {}
};
struct Node_141376990
{
    Node_141376990* pNext;                  // 0x00
    Pair_141376990 tPair;                   // 0x08
};
struct Iterator_141376990
{
    Node_141376990* pNode;                  // 0x00
    Node_141376990** ppBucket;              // 0x08
    Node_141376990** ppEnd;                 // 0x10

    Iterator_141376990& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            ++ppBucket;
            while (ppBucket < ppEnd)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
                ++ppBucket;
            }
        }
        return *this;
    }
    const Pair_141376990& operator*() const { return pNode->tPair; }
    bool operator!=(const Iterator_141376990& tOther) const { return pNode != tOther.pNode; }
};
struct Predicate_141376990
{
    void* const& pOwner;                    // 0x00

    bool operator()(Pair_141376990 tPair) const { return tPair.tValue.pOwner == pOwner; }
};

// Finds the first entry that belongs to an owner.
// 0x0000000141376990
Iterator_141376990 sub_0000000141376990(Iterator_141376990 tFirst, Iterator_141376990 tLast, Predicate_141376990 tPredicate)
{
    for (; tFirst != tLast; ++tFirst)
    {
        if (tPredicate(*tFirst))
            break;
    }
    return tFirst;
}

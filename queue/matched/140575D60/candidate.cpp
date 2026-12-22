// non-original: a one-member struct around the count keeps its store in place.
template<class T> struct One_ { T v; One_() = default; __forceinline One_(T x) : v(x) {} __forceinline operator T&() { return v; } __forceinline operator const T&() const { return v; } __forceinline T operator->() const { return v; } };
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
namespace
{
// 0x0000000140085E30
__declspec(noinline) void Member_140079D20_impl(D2BucketTable* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned long long i=0; i<pTable->nBucketCount; ++i)
        {
            D2BucketNode* pNode = pTable->pBuckets[i];
            while (pNode)
            {
                D2BucketNode* pNext = pNode->pNext;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        auto* pBuckets = pTable->pBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pTable->pBuckets = nullptr;
    }
}
}
inline void Member_140079D20(D2BucketTable* pTable) { Member_140079D20_impl(pTable); }

// A hash set: its buckets are freed before another set's are taken over.
struct Set_140575D60
{
    unsigned long long nBucketCount;        // 0x00
    void** pBuckets;                        // 0x08
    One_<unsigned long long> nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Set_140575D60(Set_140575D60& tOther)
    {
        nBucketCount = tOther.nBucketCount;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        pBuckets = tOther.pBuckets;
        tOther.nCount = 0;
        tOther.pBuckets = nullptr;
    }
    __forceinline ~Set_140575D60()
    {
        Member_140079D20((D2BucketTable*)this);
    }
    __forceinline void MoveFrom(Set_140575D60& tOther)
    {
        Member_140079D20((D2BucketTable*)this);
        nBucketCount = tOther.nBucketCount;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        pBuckets = tOther.pBuckets;
        tOther.nCount = 0;
        tOther.pBuckets = nullptr;
    }
};

struct Owner_140575D60
{
    char unk0x00[0x38];
    Set_140575D60* pSets;                   // 0x38

    void sub_0000000140575D60(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two of the sets by moving them through a temporary.
// 0x0000000140575D60
void Owner_140575D60::sub_0000000140575D60(unsigned long long nFirst, unsigned long long nSecond)
{
    Set_140575D60& tFirst = pSets[nFirst];
    Set_140575D60& tSecond = pSets[nSecond];
    Set_140575D60 tTemp(tFirst);
    tFirst.MoveFrom(tSecond);
    tSecond.MoveFrom(tTemp);
}

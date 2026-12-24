// non-original: a one-member struct around the count keeps its store in place.
template<class T> struct One_ { T v; One_() = default; __forceinline One_(T x) : v(x) {} __forceinline operator T&() { return v; } __forceinline operator const T&() const { return v; } __forceinline T operator->() const { return v; } };
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
namespace
{
// 0x0000000140077120
__declspec(noinline) void Member_14006EFD0_impl(D2BucketTable* pTable)
{
    if (pTable->pBuckets)
    {
        for (unsigned long long i=0; i<pTable->nBucketCount; ++i)
        {
            D2BucketNode* pNode = pTable->pBuckets[i];
            while (pNode)
            {
                D2BucketNode* pNext = pNode->pNext;
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
        }
        auto* pBuckets = pTable->pBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pTable->pBuckets = nullptr;
    }
}
}
inline void Member_14006EFD0(D2BucketTable* pTable) { Member_14006EFD0_impl(pTable); }

// A hash set: its buckets are freed before another set's are taken over.
struct Set_140507350
{
    unsigned long long nBucketCount;        // 0x00
    void** pBuckets;                        // 0x08
    One_<unsigned long long> nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Set_140507350(Set_140507350& tOther)
    {
        nBucketCount = tOther.nBucketCount;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        pBuckets = tOther.pBuckets;
        tOther.nCount = 0;
        tOther.pBuckets = nullptr;
    }
    __forceinline ~Set_140507350()
    {
        Member_14006EFD0((D2BucketTable*)this);
    }
    __forceinline void MoveFrom(Set_140507350& tOther)
    {
        Member_14006EFD0((D2BucketTable*)this);
        nBucketCount = tOther.nBucketCount;
        fMaxLoad = tOther.fMaxLoad;
        nCount = tOther.nCount;
        pBuckets = tOther.pBuckets;
        tOther.nCount = 0;
        tOther.pBuckets = nullptr;
    }
};

struct Owner_140507350
{
    char unk0x00[0x38];
    Set_140507350* pSets;                   // 0x38

    void sub_0000000140507350(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two of the sets by moving them through a temporary.
// 0x0000000140507350
void Owner_140507350::sub_0000000140507350(unsigned long long nFirst, unsigned long long nSecond)
{
    Set_140507350& tFirst = pSets[nFirst];
    Set_140507350& tSecond = pSets[nSecond];
    Set_140507350 tTemp(tFirst);
    tFirst.MoveFrom(tSecond);
    tSecond.MoveFrom(tTemp);
}

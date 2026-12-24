namespace { struct IAllocator_415AEB00; }
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// non-original: verified 0x140077120 kept in this unit (internal linkage, noinline) so the compiler knows what it touches, as LTCG did.
namespace {
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
__declspec(noinline)
// 0x0000000140077120
void Member_14006EFD0(D2BucketTable* pTable)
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

struct Entry_0000000140507290
{
    void* pKey;                             // 0x00
    void* pData;                            // 0x08
    void* pExtra;                           // 0x10
    float fValue;                           // 0x18

    Entry_0000000140507290(Entry_0000000140507290&& tOther)
        : pKey(tOther.pKey), pData(tOther.pData), pExtra(tOther.pExtra), fValue(tOther.fValue)
    {
        tOther.pExtra = nullptr;
        tOther.pData = nullptr;
    }
    Entry_0000000140507290& operator=(Entry_0000000140507290&& tOther)
    {
        Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this));
        fValue = tOther.fValue;
        pKey = tOther.pKey;
        pExtra = tOther.pExtra;
        pData = tOther.pData;
        tOther.pExtra = nullptr;
        tOther.pData = nullptr;
        return *this;
    }
    ~Entry_0000000140507290() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};

struct Owner_0000000140507290
{
    char aUnk00[0x38];
    Entry_0000000140507290* pBegin;         // 0x38
    Entry_0000000140507290* pEnd;           // 0x40
};

// Removes entry nIndex by moving the last entry into its place and dropping the last slot.
// 0x0000000140507290
void sub_0000000140507290(Owner_0000000140507290* pOwner, unsigned long long nIndex)
{
    Entry_0000000140507290 tLast(static_cast<Entry_0000000140507290&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Entry_0000000140507290&&>(tLast);
    pOwner->pEnd[-1].~Entry_0000000140507290();
    --pOwner->pEnd;
}

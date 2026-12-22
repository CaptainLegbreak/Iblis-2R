#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_140C200A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Table_140C206F0;
void sub_0000000140C206F0(Table_140C206F0* pMap, unsigned long long nRequested);   // 0x0000000140C206F0

// A value that may be missing.
struct Optional_140C200A0
{
    int nValue;                                 // 0x00
    bool bHasValue;                             // 0x04

    Optional_140C200A0() : bHasValue(false) {}
    Optional_140C200A0(const Optional_140C200A0& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            nValue = t.nValue;
    }
    int Or(int n) const { return bHasValue ? nValue : n; }
    bool operator==(const Optional_140C200A0& t) const
    {
        return bHasValue && t.bHasValue ? nValue == t.nValue : bHasValue == t.bHasValue;
    }
};
struct Key_140C200A0
{
    unsigned long long nId;                     // 0x00
    unsigned char nKind;                        // 0x08
    bool bFlag;                                 // 0x09
    Optional_140C200A0 tValue;                         // 0x0C

    Key_140C200A0(const Key_140C200A0& t) : nId(t.nId), nKind(t.nKind), bFlag(t.bFlag), tValue(t.tValue) {}
    bool operator==(const Key_140C200A0& t) const { return nId == t.nId && nKind == t.nKind && bFlag == t.bFlag && tValue == t.tValue; }
};

inline unsigned long long Hash_140C200A0(const Key_140C200A0& tKey)
{
    unsigned long long h = tKey.nId;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    h ^= h >> 33;
    h = (h << 5) | ((unsigned long long)(unsigned char)(tKey.nKind > 3 ? 0 : tKey.nKind) << 1) | tKey.bFlag;
    return (h << 4) | (long long)tKey.tValue.Or(8);
}

struct Node_140C200A0;
inline Node_140C200A0** FindLink_140C200A0(Node_140C200A0** ppLink, const Key_140C200A0& tKey);

struct Value_140C200A0
{
    void* p;                                    // 0x00

    Value_140C200A0() : p(nullptr) {}
};

struct Pair_140C200A0
{
    Key_140C200A0 tKey;
    Value_140C200A0 tValue;

    __forceinline void CopyFrom(const Key_140C200A0& t)
    {
        ::new (static_cast<void*>(&tKey)) Key_140C200A0(t);
        ::new (static_cast<void*>(&tValue)) Value_140C200A0();
    }
};
struct Node_140C200A0
{
    Node_140C200A0* pNext;                             // 0x00
    Pair_140C200A0 tPair;                              // 0x08
};

inline Node_140C200A0** FindLink_140C200A0(Node_140C200A0** ppLink, const Key_140C200A0& tKey)
{
    Node_140C200A0* pNode = *ppLink;
    while (pNode)
    {
        if (tKey == pNode->tPair.tKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

// A chained hash map with a power-of-two bucket count.
struct Map_140C200A0
{
    unsigned long long nBuckets;                // 0x00
    Node_140C200A0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_140C200A0& operator[](const Key_140C200A0& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x0000000140C200A0
Value_140C200A0& Map_140C200A0::operator[](const Key_140C200A0& tKey)
{
    Node_140C200A0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140C206F0(reinterpret_cast<Table_140C206F0*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    Node_140C200A0** ppBucket = &ppFirst[Hash_140C200A0(tKey) & (nBuckets - 1)];
    Node_140C200A0* pFound = *FindLink_140C200A0(ppBucket, tKey);
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_140C200A0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_140C200A0), 16);
        pFound = static_cast<Node_140C200A0*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140C206F0(reinterpret_cast<Table_140C206F0*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}

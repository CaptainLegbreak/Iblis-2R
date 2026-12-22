#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_140D33230
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Table_140C206F0;
void sub_0000000140C206F0(Table_140C206F0* pMap, unsigned long long nRequested);   // 0x0000000140C206F0

// A value that may be missing.
struct Optional_140D33230
{
    int nValue;                                 // 0x00
    bool bHasValue;                             // 0x04

    Optional_140D33230() : bHasValue(false) {}
    Optional_140D33230(const Optional_140D33230& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            nValue = t.nValue;
    }
    int Or(int n) const { return bHasValue ? nValue : n; }
    bool operator==(const Optional_140D33230& t) const
    {
        return bHasValue && t.bHasValue ? nValue == t.nValue : bHasValue == t.bHasValue;
    }
};
struct Key_140D33230
{
    unsigned long long nId;                     // 0x00
    unsigned char nKind;                        // 0x08
    bool bFlag;                                 // 0x09
    Optional_140D33230 tValue;                         // 0x0C

    Key_140D33230(const Key_140D33230& t) : nId(t.nId), nKind(t.nKind), bFlag(t.bFlag), tValue(t.tValue) {}
    bool operator==(const Key_140D33230& t) const { return nId == t.nId && nKind == t.nKind && bFlag == t.bFlag && tValue == t.tValue; }
};

inline unsigned long long Hash_140D33230(const Key_140D33230& tKey)
{
    unsigned long long h = tKey.nId;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    h ^= h >> 33;
    h = (h << 5) | ((unsigned long long)(unsigned char)(tKey.nKind > 3 ? 0 : tKey.nKind) << 1) | tKey.bFlag;
    return (h << 4) | (long long)tKey.tValue.Or(8);
}

struct Node_140D33230;
inline Node_140D33230** FindLink_140D33230(Node_140D33230** ppLink, const Key_140D33230& tKey);

// The value: a number that may be missing.
struct Value_140D33230
{
    int nValue;                                 // 0x00
    bool bHasValue;                             // 0x04

    Value_140D33230() : bHasValue(false) {}
};

struct Pair_140D33230
{
    Key_140D33230 tKey;
    Value_140D33230 tValue;

    __forceinline void CopyFrom(const Key_140D33230& t)
    {
        ::new (static_cast<void*>(&tKey)) Key_140D33230(t);
        ::new (static_cast<void*>(&tValue)) Value_140D33230();
    }
};
struct Node_140D33230
{
    Node_140D33230* pNext;                             // 0x00
    Pair_140D33230 tPair;                              // 0x08
};

inline Node_140D33230** FindLink_140D33230(Node_140D33230** ppLink, const Key_140D33230& tKey)
{
    Node_140D33230* pNode = *ppLink;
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
struct Map_140D33230
{
    unsigned long long nBuckets;                // 0x00
    Node_140D33230** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_140D33230& operator[](const Key_140D33230& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x0000000140D33230
Value_140D33230& Map_140D33230::operator[](const Key_140D33230& tKey)
{
    Node_140D33230** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140C206F0(reinterpret_cast<Table_140C206F0*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    Node_140D33230** ppBucket = &ppFirst[Hash_140D33230(tKey) & (nBuckets - 1)];
    Node_140D33230* pFound = *FindLink_140D33230(ppBucket, tKey);
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_140D33230**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_140D33230), 16);
        pFound = static_cast<Node_140D33230*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140C206F0(reinterpret_cast<Table_140C206F0*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}

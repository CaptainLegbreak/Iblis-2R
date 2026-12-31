// iblis: std:c++17
#include <new>
#include <string.h>
extern "C" int __cdecl toupper(int nCharacter);
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
#pragma function(memcmp)
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
struct Table_415AEB00 { void* pSlot0; void* (*pfnAlloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign); };
struct Array_140085440;
void sub_0000000140085440(Array_140085440* pThis, Array_140085440* pOther);   // 0x0000000140085440
struct Object_140083490;
void sub_0000000140083490(Object_140083490* pThis);   // 0x0000000140083490

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline ~Text_141311330()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    __forceinline char* begin() { return pData; }
    __forceinline char* end() { return pData + nSize; }
};
// Text that is kept in capitals.
struct UpperText_14011B300 : Text_141311330
{
    __forceinline UpperText_14011B300(const StringView& tText) : Text_141311330("", 0)
    {
        ((String_1400357E0*)this)->assign(tText.pData, tText.nSize);
        for (char& c : *this)
            c = (char)toupper(c);
    }
};
struct Object_140086290;
Object_140086290* sub_0000000140086290(Object_140086290* self, const Object_140086290* source);   // 0x0000000140086290
struct Value_14011B300
{
    char aData[0x40];                       // 0x00

    __forceinline Value_14011B300(const Value_14011B300& t) { sub_0000000140086290((Object_140086290*)this, (const Object_140086290*)&t); }
    __forceinline ~Value_14011B300() { sub_0000000140083490((Object_140083490*)this); }
};
__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pKey, unsigned long long nKeyLength);   // 0x000000014005F960
// iblis: differs the original was built knowing that this hash writes nothing but its own locals; noalias says the same, and only when the key isn't a pointer
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
bool sub_0000000140077410(Set_140077F70* pHash);   // 0x0000000140077410
struct IAllocator { virtual void Slot0(); virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment); };
struct Pair_14011B300
{
    UpperText_14011B300 tKey;                         // 0x00
    Value_14011B300 tValue;                           // 0x28

    __forceinline Pair_14011B300(const StringView& tName, const Value_14011B300& t) : tKey(tName), tValue(t) {}
};
struct Node_14011B300
{
    Node_14011B300* pNext;                            // 0x00
    Pair_14011B300 tPair;                             // 0x08

    __forceinline Node_14011B300(const StringView& tName, const Value_14011B300& t) : pNext(nullptr), tPair(tName, t) {}
};
struct Iterator_14011B300
{
    Node_14011B300* pNode;                            // 0x00
    Node_14011B300** ppBucket;                        // 0x08
    Node_14011B300** ppEnd;                           // 0x10

    __forceinline Iterator_14011B300(Node_14011B300* p, Node_14011B300** pp, Node_14011B300** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Inserted_14011B300
{
    Iterator_14011B300 tWhere;                        // 0x00
    bool bNew;                              // 0x18

    Inserted_14011B300() = default;
    __forceinline Inserted_14011B300(const Iterator_14011B300& t, const bool& b) : tWhere(t), bNew(b) {}
};
template <class T> __forceinline T Least(T a, T b) { return b >= a ? a : b; }
__forceinline bool Same(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    const unsigned long long nCompare = Least(nLeft, nRight);
    int nResult = 0;
    if (nCompare)
        nResult = memcmp(pLeft, pRight, nCompare);
    if (nResult)
        return false;
    return (int)nLeft == (int)nRight;
}
__forceinline unsigned long long HashOf(const Text_141311330& t) { return sub_000000014005F960((unsigned long long)t.pData, t.nSize); }
__forceinline Node_14011B300** FindLink(Node_14011B300** ppBucket, Node_14011B300* pNode, const Pair_14011B300& tPair, unsigned long long nLength)
{
    while (pNode)
    {
        if (Same(tPair.tKey.pData, nLength, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize))
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}
template <class T, class... A> __forceinline T* Construct(T* p, A&&... a) { return new (p) T((A&&)a...); }
template <class T> __forceinline void Destroy(T* p) { p->~T(); }
struct Map_14011B300
{
    unsigned long long nBuckets;            // 0x00
    Node_14011B300** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Node_14011B300** BucketOf(unsigned long long nHash) const { return &ppBuckets[nHash & (nBuckets - 1)]; }
    __forceinline Node_14011B300** End() const { return ppBuckets + nBuckets; }
    Inserted_14011B300 Emplace(const StringView& tName, const Value_14011B300& tValue);
};

// Adds a value under a name in capitals, unless there is one already: then the new one is thrown away again. The result
// says where the value is, and whether it is new.
// 0x000000014011B300
Inserted_14011B300 Map_14011B300::Emplace(const StringView& tName, const Value_14011B300& tValue)
{
    if (!ppBuckets)
        sub_0000000140077F70((Set_140077F70*)this, nBuckets);
    Node_14011B300* const pNew = (Node_14011B300*)sub_0000000140B3AC60()->Alloc(sizeof(Node_14011B300), 16);
    Pair_14011B300* const pPair = &pNew->tPair;
    pNew->pNext = nullptr;
    new (pPair) Pair_14011B300(tName, tValue);
    const unsigned long long nLength = pPair->tKey.nSize;
    Node_14011B300** ppBucket = BucketOf(sub_000000014005F960((unsigned long long)pPair->tKey.pData, nLength));
    Node_14011B300** const ppLink = FindLink(ppBucket, *ppBucket, *pPair, nLength);
    Node_14011B300* const pFound = *ppLink;
    if (pFound)
    {
        pPair->~Pair_14011B300();
        sub_0000000140B3AC60()->Free(pNew);
        return Inserted_14011B300(Iterator_14011B300(pFound, ppBucket, ppBuckets + nBuckets), false);
    }
    pNew->pNext = nullptr;
    *ppLink = pNew;
    ++nSize;
    if (sub_0000000140077410((Set_140077F70*)this))
        ppBucket = BucketOf(HashOf(pPair->tKey));
    return Inserted_14011B300(Iterator_14011B300(pNew, ppBucket, ppBuckets + nBuckets), true);
}

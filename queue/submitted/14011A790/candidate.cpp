// Removes the entry with the given name, ignoring case (the keys are upper case). When it is the current one, the
// current name is cleared. Returns whether there was one.
#include <cctype>
#include <new>
#include <algorithm>
__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pKey, unsigned long long nKeyLength);   // 0x000000014005F960
// iblis: differs the original was built knowing that this hash writes nothing but its own locals; noalias says the same, and only when the key isn't a pointer
__forceinline unsigned long long HashText(const void* p, unsigned long long n) { return sub_000000014005F960((unsigned long long)p, n); }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A chained node: the next link, then its key.
struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
__declspec(noalias) Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, unsigned long long pBucket, unsigned long long pKey);   // 0x0000000140064A60
// iblis: differs the original was built knowing that this search only reads the map and the key; noalias says the same, and only when the addresses aren't pointers

// The game's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* szText, unsigned long long nLength) { sub_000000014005CDB0(this, szText, nLength); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Node_14011AB80;
struct Iterator_14011AB80
{
    Node_14011AB80* pNode;                  // 0x00
    Node_14011AB80** ppBucket;              // 0x08
    Node_14011AB80** ppEnd;                 // 0x10
    __forceinline Iterator_14011AB80() {}
    __forceinline Iterator_14011AB80(Node_14011AB80* p, Node_14011AB80** pp, Node_14011AB80** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Map_14011AB80
{
    unsigned long long nBuckets;            // 0x00
    Node_14011AB80** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Iterator_14011AB80 End() const { return Iterator_14011AB80(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    // The entry under the text, or the end.
    __forceinline Iterator_14011AB80 Find(const String_140C2E2D0& tKey) const
    {
        const unsigned long long nCount = nBuckets;
        if (!ppBuckets)
            return End();
        unsigned long long nHash = HashText(tKey.pData, tKey.nSize);
        nHash &= nBuckets - 1;
        const unsigned long long& nIndex = nHash;
        Node_14011AB80** const ppFound = &ppBuckets[nIndex];
        // The search never reads its first argument, and the original doesn't set it: its value there isn't known.
        Node_14011AB80* const pNode = *(Node_14011AB80**)sub_0000000140064A60(0, (unsigned long long)ppFound, (unsigned long long)&tKey);
        Node_14011AB80** ppBucket = ppFound;
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        return Iterator_14011AB80(pNode, ppBucket, ppBuckets + nCount);
    }
    Iterator_14011AB80 Erase(const Iterator_14011AB80& tWhere);   // 0x000000014011AB80
};
struct Object_14011A790
{
    Map_14011AB80 tMap;                     // 0x00
    String_1400357E0 tCurrent;              // 0x20
};
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

template <class T> __forceinline T Least(const T& a, const T& b) { return b < a ? b : a; } 
__forceinline int CompareText(const char* const& pLeft, const unsigned long long& nLeft, const char* const& pRight, const unsigned long long& nRight)
{
    const unsigned long long nCompare = Least(nLeft, nRight);
    if (nCompare)
    {
        const int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}
__forceinline bool Equals(const String_140C2E2D0& a, const String_140C2E2D0& b)
{
    return CompareText(a.pData, a.nSize, b.pData, b.nSize) == 0;
}

// 0x000000014011A790
bool sub_000000014011A790(Object_14011A790* pObject, const String_140C2E2D0* pName)
{
    union alignas(16) Scratch
    {
        String_1400357E0 tKey;
        Iterator_14011AB80 tWhere;
        __forceinline Scratch() {}
    } tScratch;
    Iterator_14011AB80 tFound;
    {
        String_1400357E0& tKey = tScratch.tKey;
        new (&tKey) String_1400357E0("", 0);
        tKey.assign(pName->pData, pName->nSize);
        char* const pStart = tKey.pData;
        char* pEnd = pStart + tKey.nSize;
        for (char* p = pStart; p != pEnd; ++p)
            *p = (char)toupper(*p);
        char* pData = tKey.pData;
        tFound = pObject->tMap.Find((const String_140C2E2D0&)tKey);
        if (tKey.nCapacity >= 0)
            sub_0000000140B3AC60()->Free(pData);
    }
    if (tFound.pNode)
    {
        new (&tScratch.tWhere) Iterator_14011AB80(tFound);
        pObject->tMap.Erase(tScratch.tWhere);
        if (Equals((const String_140C2E2D0&)pObject->tCurrent, *pName))
            pObject->tCurrent.assign("", 0);
        return true;
    }
    return false;
}

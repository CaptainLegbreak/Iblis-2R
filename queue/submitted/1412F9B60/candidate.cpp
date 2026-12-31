// iblis: std:c++17
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1400357E0(const char* szText)
    {
        sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
    }
    // the destructor: frees the text it was given, unless it is the string's own buffer
    __forceinline void Release(char* pText)
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pText);
    }
};

// A node of the engine's string-keyed hash map; this map's nodes hold a pointer after the key.
struct Node_140C2E2D0;
struct PtrNode_1412F9B60
{
    PtrNode_1412F9B60* pNext;      // 0x00
    char aKey[0x28];                // 0x08
    void* pValue;                   // 0x30
};

unsigned long long sub_000000014005F960(const void* pData, unsigned long long nSize);   // 0x000000014005F960
__forceinline unsigned long long HashText(const void* p, unsigned long long n) { return sub_000000014005F960(p, n); }
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// A hash map from names to objects.
struct NameMap_1412F9B60
{
    unsigned long long nBucketCount;    // 0x00
    Node_140C2E2D0** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    struct Iterator
    {
        PtrNode_1412F9B60* pNode;
        Node_140C2E2D0** ppBucket;
        Node_140C2E2D0** ppEnd;
        __forceinline Iterator(PtrNode_1412F9B60* p, Node_140C2E2D0** pp, Node_140C2E2D0** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
        __forceinline bool operator==(const Iterator& tOther) const { return pNode == tOther.pNode; }
        __forceinline bool operator!=(const Iterator& tOther) const { return !(*this == tOther); }
    };
    __forceinline Iterator End() const { return Iterator(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    // The node under tKey, or null.
    __forceinline Iterator Find(const String_1400357E0& tKey, const char* pText) const
    {
        Node_140C2E2D0** ppList = ppBuckets;
        if (!ppList)
            return End();
        const unsigned long long nHash = HashText(pText, tKey.nSize);
        const unsigned long long nIndex = nHash & (nBucketCount - 1);
        Node_140C2E2D0** const ppBucket = &ppList[nIndex];
        PtrNode_1412F9B60* const pNode = *(PtrNode_1412F9B60**)sub_0000000140064A60(nIndex, ppBucket, reinterpret_cast<const String_140C2E2D0*>(&tKey));
        if (pNode)
            return Iterator(pNode, ppBucket, ppList + nBucketCount);
        return End();
    }
    __forceinline Iterator FindText(const char* szName) const
    {
        String_1400357E0 tKey(szName);
        char* const pText = tKey.pData;
        const Iterator tFound = Find(tKey, pText);
        tKey.Release(pText);
        return tFound;
    }
};
struct ILock_1412F9B60
{
    virtual void Slot0();
    virtual void Lock(int nFlags);      // 0x08
    virtual void Unlock();              // 0x10
};

struct Registry_1412F9B60
{
    char pad0x00[0xB0];
    NameMap_1412F9B60 tByName;          // 0xB0
};

struct Guard_1412F9B60
{
    ILock_1412F9B60* pLock;
    __forceinline Guard_1412F9B60(ILock_1412F9B60* pIn) : pLock(pIn) { pLock->Lock(0); }
    __forceinline ~Guard_1412F9B60() { pLock->Unlock(); }
};

struct Owner_1412F9B60
{
    char pad0x00[0x08];
    ILock_1412F9B60* pLock;             // 0x08
    Registry_1412F9B60* pRegistry;      // 0x10

    void* sub_00000001412F9B60(const char* szName);
};

// The object registered under szName, or null; looked up under the lock.
// 0x00000001412F9B60
void* Owner_1412F9B60::sub_00000001412F9B60(const char* szName)
{
    Guard_1412F9B60 tGuard(pLock);
    const NameMap_1412F9B60& tMap = pRegistry->tByName;
    const NameMap_1412F9B60::Iterator it = tMap.FindText(szName);
    if (!it.pNode)
        return nullptr;
    return it.pNode->pValue;
}

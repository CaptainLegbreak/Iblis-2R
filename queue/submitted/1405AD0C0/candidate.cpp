// iblis: std:c++17
#include <atomic>
#include <new>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_140069D50
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_140069D50(const char* pText);          // 0x0000000140069D50
};

struct Resource_14058B720;
void Release(Resource_14058B720* pShared);   // 0x000000014091C340
// iblis: differs it takes the object to release (rcx is set for the call here)

struct Named_14061FED0
{
    virtual void Slot0();   // 0x000000014091B550
    char aUnk08[0xB8];                          // 0x08
    unsigned int nHash;                         // 0xC0
    std::atomic<int> nRefs;                     // 0xC4
    unsigned char nState;                       // 0xC8

    Named_14061FED0(const char* pName);         // 0x000000014061FED0
};

// novtable is non-original: it drops this class's own vtable store.
struct __declspec(novtable) Base_1405AD0C0 : Named_14061FED0
{
    int nD0;                                    // 0xD0

    __forceinline Base_1405AD0C0(const char* pName) : Named_14061FED0(pName), nD0(0) { }
    virtual void Slot0();
};

struct Resource_14058B720 : Base_1405AD0C0
{
    // volatile is non-original: it settles the order of the stores below.
    void* volatile pD8;                        // 0xD8
    void* volatile pE0;                        // 0xE0
    void* volatile pE8;                        // 0xE8
    void* volatile pF0;                        // 0xF0
    bool bF8;                           // 0xF8

    __forceinline Resource_14058B720(const char* pName) : Base_1405AD0C0(pName) { pD8 = nullptr; pE0 = nullptr; pE8 = nullptr; pF0 = nullptr; bF8 = false; }
    virtual void Slot0();
};

struct RefPtr
{
    Resource_14058B720* pShared;                // 0x00

    RefPtr() : pShared(nullptr) {}
    RefPtr(Resource_14058B720* p) : pShared(p)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    __forceinline RefPtr& operator=(Resource_14058B720* p)
    {
        RefPtr t(p);
        Resource_14058B720* pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        return *this;
    }
    ~RefPtr()
    {
        if (pShared)
            Release(pShared);
    }
};

struct Lookup_14058B720
{
    RefPtr tShared;                             // 0x00
    bool bFlag;                                 // 0x08
    Lookup_14058B720(const RefPtr& t, bool b) : tShared(t), bFlag(b) {}
};

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
// The first argument is never read (LTCG drops its setup), so what the original passed there is not known.
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30
void sub_00000001405BBDA0(Set_140086D30* pHash, unsigned long long nCount);   // 0x00000001405BBDA0

// The same name as the map keeps it, moved from the key a caller hands in.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Pair_1405AD0C0
{
    String_1402A5050 tKey;                      // 0x00
    Resource_14058B720* pValue;                 // 0xB8

    Pair_1405AD0C0(String_1402A5050&& t) : tKey(static_cast<String_1402A5050&&>(t)), pValue(nullptr) {}
};
struct Node_1405AD0C0
{
    Node_1405AD0C0* pNext;                      // 0x00
    Pair_1405AD0C0 tPair;                       // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_1405AD0C0
{
    unsigned long long nBuckets;                // 0x00
    Node_1405AD0C0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    __forceinline Node_1405AD0C0* Find(const String_140069D50& tKey, const char* pText)
    {
        Node_1405AD0C0** ppFirst = ppBuckets;
        if (!ppFirst)
            return nullptr;
        const unsigned long long nHash = sub_0000000140064860(pText, tKey.nSize);
        unsigned long long nIndex = nBuckets - 1;
        nIndex &= nHash;
        return *(Node_1405AD0C0**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppFirst[nIndex], (const String_140CA9E50*)&tKey);
    }
    __forceinline Resource_14058B720*& operator[](String_140069D50&& tKey)
    {
        if (!ppBuckets)
            sub_0000000140086D30((Set_140086D30*)this, nBuckets);
        Node_1405AD0C0** ppFirst = ppBuckets;
        unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
        nHash &= nBuckets - 1;
        Node_1405AD0C0** ppBucket = &ppFirst[nHash];
        Node_1405AD0C0* pNode = *(Node_1405AD0C0**)sub_0000000140069FB0(nHash, (Node_140CA9E50**)ppBucket, (const String_140CA9E50*)&tKey);
        if (!pNode)
        {
            pNode = (Node_1405AD0C0*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_1405AD0C0), 0x10);
            pNode->pNext = *ppBucket;
            new (&pNode->tPair) Pair_1405AD0C0(reinterpret_cast<String_1402A5050&&>(tKey));
            *ppBucket = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
                sub_0000000140086D30((Set_140086D30*)this, nBuckets * 2);
        }
        return pNode->tPair.pValue;
    }
};

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC7EF0(sub_0000000140BC7BB0_Object* pPool, unsigned int nRequired);   // 0x0000000140BC7EF0
// iblis: differs the pool is the block pool laid out by 0x000000014002D350, the same type as Pool_BC7EF0
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000

struct Lock_1405AD0C0
{
    void* pLock;

    Lock_1405AD0C0(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1405AD0C0() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_1405AD0C0
{
    char aData[0x98];                           // 0x00
    void* pLock;                                // 0x98

    __forceinline void Reserve(unsigned int nCount)
    {
        AcquireSRWLockExclusive(&pLock);
        sub_0000000140BC7EF0((sub_0000000140BC7BB0_Object*)this, nCount);
        ReleaseSRWLockExclusive(&pLock);
    }
    __forceinline void* Allocate()
    {
        AcquireSRWLockExclusive(&pLock);
        void* pMemory = sub_0000000140BC8000((sub_0000000140BC7BB0_Object*)this);
        ReleaseSRWLockExclusive(&pLock);
        return pMemory;
    }
};

struct Table_14058B720
{
    void* pLock;                                // 0x00
    Map_1405AD0C0 tMap;                         // 0x08
    unsigned long long nCapacity;               // 0x28
    Pool_1405AD0C0 tPool;                       // 0x30

    Lookup_14058B720 sub_00000001405AD0C0(const char* pName);
};

// Finds the named resource, or makes a new one and files it under its name; the flag says whether it was there.
// 0x00000001405AD0C0
Lookup_14058B720 Table_14058B720::sub_00000001405AD0C0(const char* pName)
{
    RefPtr tResource;
    Lock_1405AD0C0 tGuard(&pLock);
    Node_1405AD0C0* pNode;
    {
        const String_140069D50 tKey(pName);
        char* pText = tKey.pData;
        pNode = tMap.Find(tKey, pText);
        if (!tKey.bNotOwned)
            sub_0000000140BB4BD0()->Free(pText);
    }
    const bool bFound = pNode != nullptr;
    if (pNode)
    {
        tResource = pNode->tPair.pValue;
    }
    else
    {
        if (tMap.nSize == nCapacity)
        {
            nCapacity += nCapacity / 2;
            sub_00000001405BBDA0((Set_140086D30*)&tMap, nCapacity);
            tPool.Reserve((unsigned int)nCapacity);
        }
        Resource_14058B720* pNew = new (tPool.Allocate()) Resource_14058B720(pName);
        {
            String_140069D50 tKey(pName);
            tMap[static_cast<String_140069D50&&>(tKey)] = pNew;
            if (!tKey.bNotOwned)
            {
                char* pOld = tKey.pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
        }
        tResource = pNew;
    }
    return Lookup_14058B720(tResource, bFound);
}

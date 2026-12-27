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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_140064800
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_140064800(const char* pText);          // 0x0000000140064800
};

struct Resource_14051CD50;
void Release(Resource_14051CD50* pShared);   // 0x00000001408AAD30
// iblis: differs it takes the object to release (rcx is set for the call here)

struct Named_1405B0580
{
    virtual void Slot0();   // 0x00000001408A9F40
    char aUnk08[0xB8];                          // 0x08
    unsigned int nHash;                         // 0xC0
    std::atomic<int> nRefs;                     // 0xC4
    unsigned char nState;                       // 0xC8

    Named_1405B0580(const char* pName);         // 0x00000001405B0580
};

// novtable is non-original: it drops this class's own vtable store.
struct __declspec(novtable) Base_14053E790 : Named_1405B0580
{
    int nD0;                                    // 0xD0

    __forceinline Base_14053E790(const char* pName) : Named_1405B0580(pName), nD0(0) { }
    virtual void Slot0();
};

struct Resource_14051CD50 : Base_14053E790
{
    // volatile is non-original: it settles the order of the stores below.
    void* volatile pD8;                        // 0xD8
    void* volatile pE0;                        // 0xE0
    void* volatile pE8;                        // 0xE8
    void* volatile pF0;                        // 0xF0
    bool bF8;                           // 0xF8

    __forceinline Resource_14051CD50(const char* pName) : Base_14053E790(pName) { pD8 = nullptr; pE0 = nullptr; pE8 = nullptr; pF0 = nullptr; bF8 = false; }
    virtual void Slot0();
};

struct RefPtr
{
    Resource_14051CD50* pShared;                // 0x00

    RefPtr() : pShared(nullptr) {}
    RefPtr(Resource_14051CD50* p) : pShared(p)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    __forceinline RefPtr& operator=(Resource_14051CD50* p)
    {
        RefPtr t(p);
        Resource_14051CD50* pOld = pShared;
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

struct Lookup_14051CD50
{
    RefPtr tShared;                             // 0x00
    bool bFlag;                                 // 0x08
    Lookup_14051CD50(const RefPtr& t, bool b) : tShared(t), bFlag(b) {}
};

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
// The first argument is never read (LTCG drops its setup), so what the original passed there is not known.
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
void sub_000000014054D2D0(Set_140077F70* pHash, unsigned long long nCount);   // 0x000000014054D2D0

// The same name as the map keeps it, moved from the key a caller hands in.
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Pair_14053E790
{
    String_14025D300 tKey;                      // 0x00
    Resource_14051CD50* pValue;                 // 0xB8

    Pair_14053E790(String_14025D300&& t) : tKey(static_cast<String_14025D300&&>(t)), pValue(nullptr) {}
};
struct Node_14053E790
{
    Node_14053E790* pNext;                      // 0x00
    Pair_14053E790 tPair;                       // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_14053E790
{
    unsigned long long nBuckets;                // 0x00
    Node_14053E790** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    __forceinline Node_14053E790* Find(const String_140064800& tKey, const char* pText)
    {
        Node_14053E790** ppFirst = ppBuckets;
        if (!ppFirst)
            return nullptr;
        const unsigned long long nHash = sub_000000014005F960(pText, tKey.nSize);
        unsigned long long nIndex = nBuckets - 1;
        nIndex &= nHash;
        return *(Node_14053E790**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppFirst[nIndex], (const String_140C2E2D0*)&tKey);
    }
    __forceinline Resource_14051CD50*& operator[](String_140064800&& tKey)
    {
        if (!ppBuckets)
            sub_0000000140077F70((Set_140077F70*)this, nBuckets);
        Node_14053E790** ppFirst = ppBuckets;
        unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        nHash &= nBuckets - 1;
        Node_14053E790** ppBucket = &ppFirst[nHash];
        Node_14053E790* pNode = *(Node_14053E790**)sub_0000000140064A60(nHash, (Node_140C2E2D0**)ppBucket, (const String_140C2E2D0*)&tKey);
        if (!pNode)
        {
            pNode = (Node_14053E790*)sub_0000000140B3AC60()->Allocate(sizeof(Node_14053E790), 0x10);
            pNode->pNext = *ppBucket;
            new (&pNode->tPair) Pair_14053E790(reinterpret_cast<String_14025D300&&>(tKey));
            *ppBucket = pNode;
            ++nSize;
            if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
                sub_0000000140077F70((Set_140077F70*)this, nBuckets * 2);
        }
        return pNode->tPair.pValue;
    }
};

struct sub_0000000140B4D810_Object;
void sub_0000000140B4DB50(sub_0000000140B4D810_Object* pPool, unsigned int nRequired);   // 0x0000000140B4DB50
// iblis: differs the pool is the block pool laid out by 0x000000014002D200, the same type as Pool_BC7EF0
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

struct Lock_14053E790
{
    void* pLock;

    Lock_14053E790(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_14053E790() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_14053E790
{
    char aData[0x98];                           // 0x00
    void* pLock;                                // 0x98

    __forceinline void Reserve(unsigned int nCount)
    {
        AcquireSRWLockExclusive(&pLock);
        sub_0000000140B4DB50((sub_0000000140B4D810_Object*)this, nCount);
        ReleaseSRWLockExclusive(&pLock);
    }
    __forceinline void* Allocate()
    {
        AcquireSRWLockExclusive(&pLock);
        void* pMemory = sub_0000000140B4DC60((sub_0000000140B4D810_Object*)this);
        ReleaseSRWLockExclusive(&pLock);
        return pMemory;
    }
};

struct Table_14051CD50
{
    void* pLock;                                // 0x00
    Map_14053E790 tMap;                         // 0x08
    unsigned long long nCapacity;               // 0x28
    Pool_14053E790 tPool;                       // 0x30

    Lookup_14051CD50 sub_000000014053E790(const char* pName);
};

// Finds the named resource, or makes a new one and files it under its name; the flag says whether it was there.
// 0x000000014053E790
Lookup_14051CD50 Table_14051CD50::sub_000000014053E790(const char* pName)
{
    RefPtr tResource;
    Lock_14053E790 tGuard(&pLock);
    Node_14053E790* pNode;
    {
        const String_140064800 tKey(pName);
        char* pText = tKey.pData;
        pNode = tMap.Find(tKey, pText);
        if (!tKey.bNotOwned)
            sub_0000000140B3AC60()->Free(pText);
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
            sub_000000014054D2D0((Set_140077F70*)&tMap, nCapacity);
            tPool.Reserve((unsigned int)nCapacity);
        }
        Resource_14051CD50* pNew = new (tPool.Allocate()) Resource_14051CD50(pName);
        {
            String_140064800 tKey(pName);
            tMap[static_cast<String_140064800&&>(tKey)] = pNew;
            if (!tKey.bNotOwned)
            {
                char* pOld = tKey.pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
        }
        tResource = pNew;
    }
    return Lookup_14051CD50(tResource, bFound);
}

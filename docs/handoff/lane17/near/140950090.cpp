// iblis: std:c++17
// Finds the resource of a file by its path, or makes a new one for it and keeps that in the table.
#include <new>
#include <utility>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

template<class T> struct Pointer { T* p; };

struct Guard
{
    _RTL_SRWLOCK* pLock;
    __forceinline Guard(_RTL_SRWLOCK* pIn) : pLock(pIn) { AcquireSRWLockExclusive(pIn); }
    __forceinline ~Guard() { ReleaseSRWLockExclusive(pLock); }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_1402A5050
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
protected:
    String_1402A5050() {}
};
struct PathBase : String_1402A5050
{
    PathBase(const char* pText);   // 0x0000000140069D50
};
struct KeptPath : PathBase
{
    __forceinline KeptPath(const char* pText) : PathBase(pText) {}
    __forceinline void Release()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            sub_0000000140BB4BD0()->Free(pData);
    }
    __forceinline void Release(char* pOld)
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            sub_0000000140BB4BD0()->Free(pOld);
    }
};
struct Path : PathBase
{
    __forceinline Path(const char* pText) : PathBase(pText) {}
    __forceinline ~Path()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            { char* pOld = pData; sub_0000000140BB4BD0()->Free(pOld); 
        }
    }
};

__declspec(noalias) unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
__declspec(noalias) Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0
struct Hash_1405BBDA0;
void sub_0000000140086D30(Hash_1405BBDA0* pHash, unsigned long long nBuckets);   // 0x0000000140086D30
void sub_00000001405BBDA0(Hash_1405BBDA0* pHash, unsigned long long nCount);   // 0x00000001405BBDA0

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC7EF0(sub_0000000140BC7BB0_Object* pPool, unsigned int nRequired);   // 0x0000000140BC7EF0
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000

extern const char g_000000014175BEF0[];   // 0x000000014175BEF0

struct Named_14061FED0
{
    const void* pVtbl;                      // 0x00
    char aPath[0xB8];                       // 0x08
    unsigned int nHash;                     // 0xC0
    long volatile nRefs;                    // 0xC4
    unsigned char nState;                   // 0xC8

    Named_14061FED0(const char* szPath);   // 0x000000014061FED0
};
struct Resource : Named_14061FED0
{
    struct Handle { void* pD0; void* pD8; __forceinline void Clear() { pD0 = nullptr; pD8 = nullptr; } } tHandle;
    void* pE0;                              // 0xE0

    __forceinline Resource(const char* szPath) : Named_14061FED0(szPath)
    {
        pVtbl = g_000000014175BEF0; *(void* volatile*)&tHandle.pD0 = nullptr; *(void* volatile*)&tHandle.pD8 = nullptr; *(void* volatile*)&pE0 = nullptr;
    }
};
void sub_00000001408F7D90(void* pMember);   // 0x00000001408F7D90
// iblis: differs it takes the object to release (rcx is set for the call here)

// A counted reference to a resource.
struct ResourceRef
{
    Resource* p;                            // 0x00

    ResourceRef() : p(nullptr) {}
    ResourceRef(Resource* pIn) : p(pIn)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ResourceRef(const ResourceRef& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    void Set(Resource* pIn)
    {
        if (pIn)
            _InterlockedExchangeAdd(&pIn->nRefs, 1);
        p = pIn;
    }
    __forceinline ResourceRef& operator=(ResourceRef&& t) { Resource* pOld = p; p = t.p; t.p = pOld; return *this; }
    __forceinline ResourceRef& operator=(Resource* pIn) { if (pIn) _InterlockedExchangeAdd(&pIn->nRefs, 1); Resource* pOld = p; p = pIn; if (pOld) sub_00000001408F7D90(pOld); return *this; }
    ResourceRef(ResourceRef&& t) : p(t.p) { t.p = nullptr; }
    ~ResourceRef()
    {
        if (p)
            sub_00000001408F7D90(p);
    }
};

struct Lookup
{
    ResourceRef tResource;                  // 0x00
    bool bFound;                            // 0x08

    Lookup(const ResourceRef& t, bool b) : tResource(t), bFound(b) {}
};

struct Node
{
    Node* pNext;                            // 0x00
    String_1402A5050 tKey;                  // 0x08
    Resource* pValue;                       // 0xC0

    __forceinline Node(Node* pNextIn, String_1402A5050&& t) : pNext(pNextIn), tKey(std::move(t)), pValue(nullptr) {}
};

__forceinline Pointer<Node*> Wrap(Node** p) { Pointer<Node*> t; t.p = p; return t; }
struct Iter { unsigned long long nIndex; Node** pp; };
struct Map
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    __forceinline Node* FindText(const char* szText) const
    {
        KeptPath tKey(szText);
        char* const& pKept = tKey.pData;
        char* pData = pKept;
        Node* pNode;
        if (!ppBuckets)
            pNode = nullptr;
        else
        {
            Node** pp = ppBuckets;
            struct W_nIndex_2 { unsigned long long v; }; W_nIndex_2 w_nIndex; w_nIndex.v = sub_0000000140064860(pData, tKey.nSize) & (nBuckets - 1);
            pNode = *(Node**)sub_0000000140069FB0(w_nIndex.v, (Node_140CA9E50**)&pp[w_nIndex.v], (const String_140CA9E50*)&tKey);
        }
        tKey.Release(pData);
        return pNode;
    }
    __forceinline Node* Find(const Path& tKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node** pp = ppBuckets;
        unsigned long long nIndex = sub_0000000140064860(tKey.pData, tKey.nSize) & (nBuckets - 1);
        return *(Node**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&pp[nIndex], (const String_140CA9E50*)&tKey);
    }
    __forceinline Node* Insert(Pointer<Node*> tBucket, Path&& tKey)
    {
        Node* pNode; pNode = (Node*)sub_0000000140BB4BD0()->Allocate(sizeof(Node), 16);
        new (pNode) Node(*tBucket.p, std::move(tKey));
        *tBucket.p = pNode;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoad)
            sub_0000000140086D30((Hash_1405BBDA0*)this, nBuckets * 2);
        return pNode;
    }
    __forceinline Resource*& operator[](Path&& tKey)
    {
        if (!ppBuckets)
            sub_0000000140086D30((Hash_1405BBDA0*)this, nBuckets);
        Node** pp = ppBuckets;
        unsigned long long nIndex = sub_0000000140064860(tKey.pData, tKey.nSize) & (nBuckets - 1);
        Pointer<Node*> tBucket; tBucket.p = &pp[nIndex];
        Node** ppLink = (Node**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)tBucket.p, (const String_140CA9E50*)&tKey); Node* pFound = *ppLink;
        if (!pFound)
            pFound = Insert(tBucket, std::move(tKey));
        return pFound->pValue;
    }
};

struct Pool
{
    char aPool[0x98];                       // 0x00
    _RTL_SRWLOCK tLock;                     // 0x98

    __forceinline void Reserve(unsigned int nCount)
    {
        Guard tGuard(&tLock);
        sub_0000000140BC7EF0((sub_0000000140BC7BB0_Object*)this, nCount);
    }
    __forceinline void* Allocate()
    {
        Guard tGuard(&tLock);
        return sub_0000000140BC8000((sub_0000000140BC7BB0_Object*)this);
    }
};

class Table
{
public:
    _RTL_SRWLOCK tLock;                     // 0x00
    Map tMap;                               // 0x08
    unsigned long long nCapacity;           // 0x28
    Pool tPool;                             // 0x30

    Lookup FindOrMake(const char* szPath);
};

// 0x0000000140950090
Lookup Table::FindOrMake(const char* szPath)
{
    ResourceRef tResource;
    Guard tGuard(&tLock);
    Node* pNode = tMap.FindText(szPath);
    bool bFound = false;
    if (pNode) bFound = true;
    if (pNode)
        tResource.Set(pNode->pValue);
    else
    {
        if (tMap.nSize == nCapacity)
        {
            nCapacity = nCapacity + nCapacity / 2;
            sub_00000001405BBDA0((Hash_1405BBDA0*)&tMap, nCapacity);
            tPool.Reserve((unsigned int)nCapacity);
        }
        Resource* pResource = new (tPool.Allocate()) Resource(szPath);
        tMap[Path(szPath)] = pResource;
        tResource.Set(pResource);
    }
    return Lookup(tResource, bFound);
}

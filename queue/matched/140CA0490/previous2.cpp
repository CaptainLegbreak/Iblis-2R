// iblis: std:c++17
// bring an object's pixels into the cache, loading its file when they are not there
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Resource_140CA0490;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140CA0490
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140CA0490
{
    unsigned long long aWords[10];

    Function_140CA0490() { aWords[0] = 1; }
    ~Function_140CA0490()
    {
        Handler_140CA0490* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140CA0490*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140CA0490*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_140CA0490
{
    Resource_140CA0490* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140CA0490(const Handle_140CA0490& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140CA0490()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_140CA0490;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_140CA0490 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_140CA0490& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_140CA0490 LoadNow(const Request_140CA0490& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_140CA0490
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140CA0490 tOnLoaded;           // 0xC0

    Request_140CA0490(const char* t) : sPath(t), nPriority(100) {}
};

struct Resource_140CA0490
{
    int nState;                             // 0x00
    void* pData;                            // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline int GetState() const
    {
        const int n = nState;
        _ReadWriteBarrier();                // an atomic load
        return n;
    }
};

struct Node_0000000140CA3D00
{
    void* pData;                            // 0x00
    int nSize;                              // 0x08
    void* pKey;                             // 0x10
    Node_0000000140CA3D00* pNext;           // 0x18
    Node_0000000140CA3D00* pPrev;           // 0x20
};
struct List_0000000140CA3D00
{
    unsigned int nCapacity;                 // 0x00
    unsigned int nTotalSize;                // 0x04
    int nCount;                             // 0x08
    char pad0C[0xC];
    int nMaxCount;                          // 0x18
    char pad1C[4];
    Node_0000000140CA3D00* pHead;           // 0x20
    Node_0000000140CA3D00* pTail;           // 0x28
    Node_0000000140CA3D00* pFreeHead;       // 0x30
    Node_0000000140CA3D00* pFreeTail;       // 0x38
    void (*pfnRelease)(Node_0000000140CA3D00* pEntry);    // 0x40
    int nRequests;                          // 0x48
    int nAllocations;                       // 0x4C
};
extern List_0000000140CA3D00 g_0000000141F58EA0;   // 0x0000000141F58EA0
// iblis: differs the whole list, of which 0x140CA0A40 names only the count
// Unlinks a node from the intrusive list and clears its links.
namespace {
// 0x0000000140CA3D00
__declspec(noinline) void sub_0000000140CA3D00(List_0000000140CA3D00* pList, Node_0000000140CA3D00* pNode)
{
    Node_0000000140CA3D00* pHead = pList->pHead;
    if (!pHead)
        return;
    if (pNode == pHead)
    {
        Node_0000000140CA3D00* pNext = pHead->pNext;
        pList->pHead = pNext;
        if (pNext)
            pNext->pPrev = nullptr;
        else
            pList->pTail = nullptr;
        pHead->pNext = nullptr;
        pHead->pPrev = nullptr;
        return;
    }
    Node_0000000140CA3D00* pTail = pList->pTail;
    if (pNode == pTail)
    {
        Node_0000000140CA3D00* pPrev = pTail->pPrev;
        pList->pTail = pPrev;
        pPrev->pNext = nullptr;
    }
    else
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
    }
    pNode->pNext = nullptr;
    pNode->pPrev = nullptr;
}
}
Node_0000000140CA3D00* sub_0000000140CA3A90(List_0000000140CA3D00* pCache, unsigned int nSize, void* pKey);   // 0x0000000140CA3A90
extern "C" void* memset(void* pDest, int nValue, unsigned long long nBytes);

#pragma pack(push, 4)
struct Frame_140CA0490
{
    int aPad[3];                            // 0x00
    unsigned long long pPixels;             // 0x0C
};
#pragma pack(pop)
struct FrameFile_140CA0490
{
    int aPad[4];                            // 0x00
    unsigned int nOffset;                   // 0x10
};
union FrameEntry_140CA0490
{
    Frame_140CA0490 tLoaded;
    FrameFile_140CA0490 tFile;
};
struct Object_140CA0490
{
    char aPad[0x48];                        // 0x00
    int nOffset;                            // 0x48
    int nBytes;                             // 0x4C
    int nFrames;                            // 0x50
    FrameEntry_140CA0490* pFrames;          // 0x58
    const char* pPath;                      // 0x60
    Node_0000000140CA3D00* pNode;           // 0x68
    unsigned long long nFileKey;            // 0x70
};
// Makes a node the most recently used one.
__forceinline void Touch(List_0000000140CA3D00* pList, Node_0000000140CA3D00* pNode)
{
    if (!pList->nCount)
        return;
    ++pList->nAllocations;
    sub_0000000140CA3D00(pList, pNode);
    if (!pList->pTail)
    {
        pList->pHead = pNode;
        pList->pTail = pNode;
    }
    else
    {
        pList->pTail->pNext = pNode;
        pNode->pPrev = pList->pTail;
        pList->pTail = pNode;
    }
}

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nBytes);
extern List_0000000140CA3D00 g_0000000141F58E50;   // 0x0000000141F58E50
bool sub_0000000140CA0AB0();   // 0x0000000140CA0AB0
struct BlzHashTable;
void sub_0000000140CA0B30(BlzHashTable* pUnused, unsigned long long nBuckets);   // 0x0000000140CA0B30

struct MapNode_140CA0490
{
    MapNode_140CA0490* pNext;               // 0x00
    unsigned long long nKey;                // 0x08
    Node_0000000140CA3D00* pValue;          // 0x10
};

// A chained hash map with 64-bit keys (fmix64 hash, power-of-two bucket count).
struct Map_140CA0490
{
    unsigned long long nBuckets;            // 0x00
    MapNode_140CA0490** ppBuckets;          // 0x08
    unsigned long long nSize;               // 0x10

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    __forceinline MapNode_140CA0490** Link(MapNode_140CA0490** ppLink, unsigned long long nKey) const
    {
        for (MapNode_140CA0490* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline MapNode_140CA0490* Find(unsigned long long nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        return *Link(&ppBuckets[Hash(nKey) & (nBuckets - 1)], nKey);
    }
    __forceinline Node_0000000140CA3D00*& operator[](unsigned long long nKey)
    {
        if (!ppBuckets)
            sub_0000000140CA0B30(nullptr, nBuckets);
        MapNode_140CA0490** ppBucket = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        MapNode_140CA0490* pNode = *Link(ppBucket, nKey);
        if (!pNode)
        {
            pNode = static_cast<MapNode_140CA0490*>(sub_0000000140BB4BD0()->Allocate(sizeof(MapNode_140CA0490), 0x10));
            pNode->pNext = *ppBucket;
            pNode->nKey = nKey;
            pNode->pValue = nullptr;
            *ppBucket = pNode;
            ++nSize;
            sub_0000000140CA0AB0();
        }
        return pNode->pValue;
    }
};
extern Map_140CA0490 g_0000000141D226E8;   // 0x0000000141D226E8
// iblis: differs the whole map; the other units name only what they use of it

namespace {
// Copies an object's pixels out of its file, which is kept in a cache of its own.
// 0x0000000140CA0740
__declspec(noinline) void sub_0000000140CA0740(const Handle_140CA0490* pResource, Object_140CA0490* pObject)
{
    const unsigned long long nKey = pObject->nFileKey;
    Node_0000000140CA3D00* pFile;
    if (MapNode_140CA0490* pFound = g_0000000141D226E8.Find(nKey))
    {
        pFile = pFound->pValue;
        Touch(&g_0000000141F58E50, pFile);
    }
    else
    {
        const unsigned int nBytes = static_cast<unsigned int>(pResource->pObject->nSize);
        pFile = sub_0000000140CA3A90(&g_0000000141F58E50, nBytes, reinterpret_cast<void*>(nKey));
        g_0000000141D226E8[nKey] = pFile;
        memcpy(pFile->pData, pResource->pObject->pData, nBytes);
    }
    memcpy(pObject->pFrames, static_cast<char*>(pFile->pData) + pObject->nOffset, pObject->nBytes);
}
}


// 0x0000000140CA0490
int sub_0000000140CA0490(Object_140CA0490* pObject, int bLater)
{
    if (pObject->pNode)
    {
        Touch(&g_0000000141F58EA0, pObject->pNode);
        return 1;
    }
    if (!pObject->nFrames)
        return 0;
    const Handle_140CA0490 tResource(GetLoader()->LoadNow(Request_140CA0490(pObject->pPath), bLater == 0));
    if (tResource.pObject->GetState() != 3)
        return 0;
    pObject->pNode = sub_0000000140CA3A90(&g_0000000141F58EA0, pObject->nBytes, pObject);
    pObject->pFrames = static_cast<FrameEntry_140CA0490*>(pObject->pNode->pData);
    memset(pObject->pNode->pData, 0, pObject->nBytes);
    sub_0000000140CA0740(&tResource, pObject);
    const unsigned long long pBase = reinterpret_cast<unsigned long long>(pObject->pFrames);
    for (int i = 0; i < pObject->nFrames; ++i)
        pObject->pFrames[i].tLoaded.pPixels = pBase + pObject->pFrames[i].tFile.nOffset;
    return 1;
}

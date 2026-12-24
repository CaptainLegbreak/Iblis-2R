// iblis: std:c++17
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void Sleep(unsigned long dwMilliseconds);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Path
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Path(const Path& other);     // 0x00000001400F2880
    __forceinline Path(const char* pText, int);
    __forceinline ~Path()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// The constructor from text as a class of its own, so each constructor keeps its marker.
struct TextPath : public Path
{
    TextPath(const char* pText);     // 0x0000000140064800
};

__forceinline Path::Path(const char* pText, int)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 0x800000000000000FULL;
    *pData = 0;
    unsigned long long nLength;
    if (*pText)
    {
        nLength = strlen(pText);
        nCapacity = 0x800000000000009AULL;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
    }
    else
    {
        nLength = 0;
        nCapacity = 0x800000000000009AULL;
        ((String_1400357E0*)this)->reserve(0);
    }
    pData[nLength] = 0;
    nSize = nLength;
}

unsigned long long sub_00000001404BA0A0(void* pHash, Path tKey);   // 0x00000001404BA0A0
// iblis: differs the key is the path type of this unit, the same bytes as Payload_14025E210

struct Resource
{
    long volatile nReferences;      // 0x00
};

struct Node_1407E07F0
{
    Node_1407E07F0* pNext;                    // 0x00
    char aKey[0xB8];                // 0x08
    Resource* pValue;               // 0xC0
};

struct sub_00000001404CB310_Node;
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310

// The map's bucket count.
extern unsigned long long g_0000000141C1C440;   // 0x0000000141C1C440
// The map's buckets.
extern Node_1407E07F0** g_0000000141C1C448;   // 0x0000000141C1C448

struct PathIterator_1407E28A0
{
    Node_1407E07F0* pNode;                    // 0x00
    Node_1407E07F0** ppBucket;                // 0x08
    Node_1407E07F0** ppEnd;                   // 0x10

    __forceinline PathIterator_1407E28A0(Node_1407E07F0* pNodeIn, Node_1407E07F0** ppBucketIn, Node_1407E07F0** ppEndIn) : pNode(pNodeIn), ppBucket(ppBucketIn), ppEnd(ppEndIn) {}
};

__forceinline PathIterator_1407E28A0 End()
{
    return PathIterator_1407E28A0(nullptr, g_0000000141C1C448 + g_0000000141C1C440, g_0000000141C1C448 + g_0000000141C1C440);
}

__forceinline PathIterator_1407E28A0 FindText(const char* pText);
template <bool bSearch>
__forceinline PathIterator_1407E28A0 Find(const Path& tKey)
{
    if (!g_0000000141C1C448)
        return End();
    unsigned long long nHash = sub_00000001404BA0A0(nullptr, tKey);
    Node_1407E07F0** ppBuckets = g_0000000141C1C448;
    unsigned long long nBuckets = g_0000000141C1C440;
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_1407E07F0** ppHead = &ppBuckets[nIndex];
    Node_1407E07F0* pNode = ((Node_1407E07F0*)sub_00000001404CB310(bSearch ? (void*)nIndex : nullptr, (sub_00000001404CB310_Node*)ppHead, (void**)&tKey))->pNext;
    if (!pNode)
        ppHead = ppBuckets + nBuckets;
    return PathIterator_1407E28A0(pNode, ppHead, ppBuckets + nBuckets);
}

__forceinline PathIterator_1407E28A0 FindText(const char* pText)
{
    TextPath tKey(pText);
    return Find<false>(tKey);
}

struct ExclusiveLock
{
    _RTL_SRWLOCK* pLock;            // 0x00
    bool bLocked;                   // 0x08

    __forceinline void Unlock()
    {
        ReleaseSRWLockExclusive(pLock);
        bLocked = false;
    }
    __forceinline void Lock()
    {
        AcquireSRWLockExclusive(pLock);
        bLocked = true;
    }
};

struct ResourcePtr
{
    Resource* p;                    // 0x00

    __forceinline ResourcePtr() : p(nullptr) {}
    __forceinline ResourcePtr(Resource* pIn) : p(pIn) { _InterlockedExchangeAdd(&p->nReferences, 1); }
    ResourcePtr(const ResourcePtr&);
};

struct Lookup_1407E28A0
{
    const char* szPath;             // 0x00

    ResourcePtr Get(ExclusiveLock& tLock) const;
};

// Looks a path up in the resource table under a shared lock. While its entry is still being filled in, the lock is
// let go for a moment and the path looked up again. Gives a counted reference, or none when the path isn't there.
// 0x00000001407E28A0
ResourcePtr Lookup_1407E28A0::Get(ExclusiveLock& tLock) const
{
    PathIterator_1407E28A0 it = FindText(szPath);
    while (it.pNode)
    {
        if (it.pNode->pValue)
            return ResourcePtr(it.pNode->pValue);
        tLock.Unlock();
        Sleep(0);
        tLock.Lock();
        it = Find<true>(Path(szPath, 0));
    }
    return ResourcePtr();
}

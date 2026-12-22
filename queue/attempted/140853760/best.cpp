// iblis: std:c++17
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* SRWLock);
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0
// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Path
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    Path(const char* pText);     // 0x0000000140069D50
    Path(const Path& other);     // 0x0000000140111C30
    __forceinline Path(const char* pText, int);
    __forceinline ~Path()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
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
        sub_000000014005CEC0((String_140035890*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
    }
    else
    {
        nLength = 0;
        nCapacity = 0x800000000000009AULL;
        sub_000000014005CEC0((String_140035890*)this, 0);
    }
    pData[nLength] = 0;
    nSize = nLength;
}

unsigned long long sub_0000000140528980(void* pHash, Path tKey);   // 0x0000000140528980

struct Resource
{
    long volatile nReferences;      // 0x00
};

struct Node
{
    Node* pNext;                    // 0x00
    char aKey[0xB8];                // 0x08
    Resource* pValue;               // 0xC0
};

struct sub_0000000140539BB0_Node;
sub_0000000140539BB0_Node* sub_0000000140539BB0(void* pThis, sub_0000000140539BB0_Node* pHead, void** ppKey);   // 0x0000000140539BB0

// The map's bucket count.
extern unsigned long long g_0000000141D0B610;   // 0x0000000141D0B610
// The map's buckets.
extern Node** g_0000000141D0B618;   // 0x0000000141D0B618

struct Iterator
{
    Node* pNode;                    // 0x00
    Node** ppBucket;                // 0x08
    Node** ppEnd;                   // 0x10

    __forceinline Iterator(Node* pNodeIn, Node** ppBucketIn, Node** ppEndIn) : pNode(pNodeIn), ppBucket(ppBucketIn), ppEnd(ppEndIn) {}
};

__forceinline Iterator End()
{
    return Iterator(nullptr, g_0000000141D0B618 + g_0000000141D0B610, g_0000000141D0B618 + g_0000000141D0B610);
}

__forceinline Iterator FindText(const char* pText);
__forceinline Iterator Find(const Path& tKey)
{
    if (!g_0000000141D0B618)
        return End();
    unsigned long long nHash = sub_0000000140528980(nullptr, tKey);
    struct W_ppBuckets_2 { Node** v; }; W_ppBuckets_2 w_ppBuckets; w_ppBuckets.v = g_0000000141D0B618; Node**& ppBuckets = w_ppBuckets.v;
    unsigned long long nBuckets = g_0000000141D0B610;
    Node** ppHead = &ppBuckets[nHash & (nBuckets - 1)];
    Node* pNode = ((Node*)sub_0000000140539BB0((void*)ppHead, (sub_0000000140539BB0_Node*)ppHead, (void**)&tKey))->pNext;
    if (!pNode)
        ppHead = ppBuckets + nBuckets;
    return Iterator(pNode, ppHead, ppBuckets + nBuckets);
}

__forceinline Iterator FindText(const char* pText)
{
    Path tKey(pText);
    return Find(tKey);
}

struct SharedLock
{
    _RTL_SRWLOCK* pLock;            // 0x00
    bool bLocked;                   // 0x08

    __forceinline void Unlock()
    {
        ReleaseSRWLockShared(pLock);
        bLocked = false;
    }
    __forceinline void Lock()
    {
        AcquireSRWLockShared(pLock);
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

struct Lookup_140853760
{
    const char* szPath;             // 0x00

    ResourcePtr Get(SharedLock& tLock) const;
};

// Looks a path up in the resource table under a shared lock. While its entry is still being filled in, the lock is
// let go for a moment and the path looked up again. Gives a counted reference, or none when the path isn't there.
// 0x0000000140853760
ResourcePtr Lookup_140853760::Get(SharedLock& tLock) const
{
    Iterator it = FindText(szPath);
    while (it.pNode)
    {
        if (it.pNode->pValue)
            return ResourcePtr(it.pNode->pValue);
        tLock.Unlock();
        Sleep(0);
        tLock.Lock();
        it = Find(Path(szPath, 0));
    }
    return ResourcePtr();
}

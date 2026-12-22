// iblis: std:c++17
#include <atomic>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
extern "C" char _InterlockedCompareExchange8(char volatile* pTarget, char nExchange, char nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedCompareExchange8, _InterlockedExchange8)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0
// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Path
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x9B];                         // 0x18

    __forceinline Path(const char* pText);
    __forceinline void Release(char* pOld)
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            sub_0000000140BB4BD0()->Free(pOld);
    }
};

__forceinline Path::Path(const char* pText)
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


__declspec(noalias) unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860


// A request for a file.
struct Request
{
    char aUnk00[8];                         // 0x00
    const char* szPath;                     // 0x08
};

// The bytes that were read from the file.
struct FileData
{
    char aUnk00[8];                         // 0x00
    const void* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};

struct Resource_1408F7D90
{
    char aUnk00[0xC4];                      // 0x00
    std::atomic<int> nReferences;           // 0xC4
    std::atomic<unsigned char> nState;      // 0xC8

    void Release();   // 0x00000001408F7D90
};

// A counted reference to a resource.
struct ResourcePtr
{
    Resource_1408F7D90* p;                  // 0x00

    __forceinline ResourcePtr() : p(nullptr) {}
    __forceinline ResourcePtr(Resource_1408F7D90* pIn) : p(pIn) { if (p) p->nReferences.fetch_add(1); }
    __forceinline ~ResourcePtr() { if (p) p->Release(); }
    __forceinline void Set(Resource_1408F7D90* pIn) { if (pIn) pIn->nReferences.fetch_add(1); p = pIn; }
};

struct Node
{
    Node* pNext;                            // 0x00
    char aKey[0xB8];                        // 0x08
    Resource_1408F7D90* pValue;             // 0xC0
};
struct Node_140CA9E50;
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct ResourceTable
{
    _RTL_SRWLOCK tLock;                     // 0x00
    unsigned long long nBuckets;            // 0x08
    Node** ppBuckets;                       // 0x10

    struct Guard
    {
        _RTL_SRWLOCK* pLock;
        Guard(_RTL_SRWLOCK* pIn) : pLock(pIn) { AcquireSRWLockExclusive(pLock); }
        ~Guard() { ReleaseSRWLockExclusive(pLock); }
    };
    __forceinline Node* Find(const Path& tKey, char* pData)
    {
        Node** ppList = ppBuckets;
        if (!ppList)
            return nullptr;
        unsigned long long nIndex = sub_0000000140064860(pData, tKey.nSize) & (nBuckets - 1);
        return *(Node**)sub_0000000140069FB0(nIndex, (Node_140CA9E50**)&ppList[nIndex], (const String_140CA9E50*)&tKey);
    }
    __forceinline Node* FindText(const char* szName)
    {
        Path tKey(szName);
        // non-original: the text's address is kept for the release; the linker knew that neither callee changes the key
        char* const& pKept = tKey.pData;
        char* pData = pKept;
        Node* pNode = Find(tKey, pData);
        tKey.Release(pData);
        return pNode;
    }
    __forceinline ResourcePtr Acquire(const char* szName)
    {
        ResourcePtr tResult;
        {
            Guard tGuard(&tLock);
            Node* pNode = FindText(szName);
            if (pNode)
                tResult.Set(pNode->pValue);
        }
        return tResult;
    }
};

struct Resource_1408F7D90;
// Fills the resource from the file's bytes, after which it counts as ready.
void sub_00000001408F7780(Resource_1408F7D90* pResource, const void* pData, unsigned long long nSize, bool bLoaded);   // 0x00000001408F7780

struct Instance_1415BB0D0
{
    char aUnk00[0x16258];                   // 0x00000
    ResourceTable tPending;               // 0x16258
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

// The instance is never null, which the linker knew; written as the checked conversion it leaves a plain address.
__forceinline ResourceTable* GetPending()
{
    Instance_1415BB0D0* pInstance = sub_000000014085BA30();
    __assume(pInstance != nullptr);
    return pInstance ? &pInstance->tPending : nullptr;
}

// Called when a file has finished loading: finds the waiting resource by its path, and when the load went well fills it
// from the file's bytes. Otherwise the resource counts as ready with nothing in it.
// 0x00000001408F86E0
void sub_00000001408F86E0(const Request* pRequest, FileData* const* ppFile, const int* pResult)
{
    const int nResult = *pResult;
    ResourceTable* pTable = GetPending();
    ResourcePtr tResource = pTable->Acquire(pRequest->szPath);
    Resource_1408F7D90* pResource = tResource.p;
    if (pResource)
    {
        if (nResult == 3)
            sub_00000001408F7780(pResource, (*ppFile)->pData, (*ppFile)->nSize, true);
        else
            pResource->nState = 4;
    }
}

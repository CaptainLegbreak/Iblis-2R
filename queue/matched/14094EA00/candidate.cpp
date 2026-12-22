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
unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400


// The shared owner's reference counts, as the standard library's shared pointer keeps them.
struct RefCount_14097E760
{
    void* pVtbl;                            // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool AddUseIfAlive()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Desc_14097E760;
struct WeakDesc
{
    Desc_14097E760* pDesc;                  // 0x00
    RefCount_14097E760* pRep;               // 0x08
};
struct DescPtr_14097E760
{
    Desc_14097E760* pDesc;                  // 0x00
    RefCount_14097E760* pRep;               // 0x08

    DescPtr_14097E760(const WeakDesc& tWeak) : pDesc(tWeak.pDesc), pRep(tWeak.pRep)
    {
        if (pRep && !pRep->AddUseIfAlive())
            pDesc = nullptr;
    }
    DescPtr_14097E760(const DescPtr_14097E760&);
    ~DescPtr_14097E760();
};

struct Handle_14097E700
{
    void* pObject;                          // 0x00
    void* pExtra;                           // 0x08

    bool Set(DescPtr_14097E760 tDesc);   // 0x000000014097E760
    __forceinline bool Open(const WeakDesc& tDesc) { return Set(DescPtr_14097E760(tDesc)); }
};

// A name's FNV-1a hash.
struct NameHash
{
    unsigned int nHash;

    __forceinline NameHash() : nHash(0x811C9DC5) {}
    __forceinline explicit NameHash(unsigned int nValue) : nHash(nValue) {}
    __forceinline NameHash(const NameHash& tOther) : nHash(tOther.nHash) {}
};

// Hashes a terminated text on from tHash; the first step is inlined here, the rest recurses.
__forceinline NameHash HashText(const char* szText, const NameHash& tHash)
{
    if (*szText)
    {
        unsigned int nValue = (unsigned char)*szText;
        nValue ^= tHash.nHash;
        return NameHash(sub_00000001402C2400(szText + 1, nValue * 0x1000193));
    }
    return tHash;
}

struct TimelineData
{
    void* p00;                              // 0x00
    const char** pszName;                   // 0x08
};
#pragma pack(push, 4)
struct FileData
{
    char aUnk00[0x60];                      // 0x00
    int nCount;                             // 0x60
    TimelineData** ppData;                  // 0x64
};
#pragma pack(pop)

struct Resource_14094EC60
{
    char aUnk00[0xC4];                      // 0x00
    std::atomic<int> nReferences;           // 0xC4
    std::atomic<unsigned char> nState;      // 0xC8
    char aUnkC9[7];                         // 0xC9
    Handle_14097E700 tFile;                 // 0xD0
    TimelineData* pData;                    // 0xE0
    const char** pszName;                   // 0xE8
    unsigned int nNameHash;                 // 0xF0
};
void sub_000000014094EC60(Resource_14094EC60* pResource);   // 0x000000014094EC60
// iblis: differs the resource is passed in rcx

// A counted reference to a resource.
struct ResourcePtr
{
    Resource_14094EC60* p;                  // 0x00

    __forceinline ResourcePtr() : p(nullptr) {}
    __forceinline ResourcePtr(Resource_14094EC60* pIn) : p(pIn) { if (p) p->nReferences.fetch_add(1); }
    __forceinline ~ResourcePtr() { if (p) sub_000000014094EC60(p); }
    __forceinline void Set(Resource_14094EC60* pIn) { if (pIn) pIn->nReferences.fetch_add(1); p = pIn; }
};

struct Node
{
    Node* pNext;                            // 0x00
    char aKey[0xB8];                        // 0x08
    Resource_14094EC60* pValue;             // 0xC0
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

struct Instance_1415BB0D0
{
    char aUnk00[0x160B8];                   // 0x00000
    ResourceTable tTimelines;               // 0x160B8
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

// The instance is never null, which the linker knew; written as the checked conversion it leaves a plain address.
__forceinline ResourceTable* GetTimelines()
{
    Instance_1415BB0D0* pInstance = sub_000000014085BA30();
    __assume(pInstance != nullptr);
    return pInstance ? &pInstance->tTimelines : nullptr;
}

// Called when a timeline file has finished loading: finds the waiting resource by its path, and when the load went well
// takes the file over and notes its data, name and name hash. Whatever came of it, the resource then counts as ready.
// 0x000000014094EA00
void sub_000000014094EA00(const char** pszPath, const WeakDesc& tFile, int nResult)
{
    ResourceTable* pTable = GetTimelines();
    ResourcePtr tResource = pTable->Acquire(*pszPath);
    Resource_14094EC60* pResource = tResource.p;
    if (pResource)
    {
        bool bReady = true;
        if (nResult == 3)
        {
            unsigned char nExpected = 2;
            if (pResource->nState.compare_exchange_strong(nExpected, 3))
            {
                if (pResource->tFile.Open(tFile))
                {
                    FileData* pFile = (FileData*)pResource->tFile.pExtra;
                    if (pFile->nCount == 1)
                    {
                        pResource->pData = *pFile->ppData;
                        pResource->pszName = pResource->pData->pszName;
                        pResource->nNameHash = HashText(*pResource->pszName, NameHash()).nHash;
                    }
                }
            }
            else
                bReady = false;
        }
        if (bReady)
            pResource->nState = 4;
    }
}

// iblis: std:c++17
// load a cel file by name, copy it out and mark it as ready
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

struct Resource_140CA0D30;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140CA0D30
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140CA0D30
{
    unsigned long long aWords[10];

    Function_140CA0D30() { aWords[0] = 1; }
    ~Function_140CA0D30()
    {
        Handler_140CA0D30* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140CA0D30*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140CA0D30*>(this);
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
struct Handle_140CA0D30
{
    Resource_140CA0D30* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140CA0D30(const Handle_140CA0D30& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140CA0D30()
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

struct Request_140CA0D30;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_140CA0D30 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_140CA0D30& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_140CA0D30 LoadNow(const Request_140CA0D30& tRequest)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, 0);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_140CA0D30
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140CA0D30 tOnLoaded;           // 0xC0

    Request_140CA0D30(const char* t) : sPath(t), nPriority(100) {}
};

extern "C" unsigned long long strlen(const char* pText);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nBytes);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nBytes);

__forceinline void CopyText(char* pDest, const char* pText, unsigned long long nSize)
{
    const unsigned long long nText = strlen(pText);
    const unsigned long long nLength = nText < nSize - 1 ? nText : nSize - 1;
    memcpy(pDest, pText, nLength);
    pDest[nLength] = 0;
}

unsigned long long sub_0000000140238060(char* pBuffer, const char* pText, unsigned long long nSize);   // 0x0000000140238060

struct Resource_140CA0D30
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
struct CelFile_140CA0D30
{
    unsigned int nVersion;                  // 0x00
    unsigned int nFlags;                    // 0x04
    int nPad08;                             // 0x08
    int nPad0C;                             // 0x0C
    int nDirections;                        // 0x10
    int nFrames;                            // 0x14
    unsigned int aOffsets[1];               // 0x18
};
struct Cel_140CA0D30
{
    char aPad[0x18];                        // 0x00
    int nField18;                           // 0x18
};

// 0x0000000140CA0D30
CelFile_140CA0D30* sub_0000000140CA0D30(const char* pName)
{
    char aPath[0x104];
    CopyText(aPath, pName, sizeof(aPath));
    sub_0000000140238060(aPath, ".dc6", sizeof(aPath));
    const Handle_140CA0D30 tResource(GetLoader()->LoadNow(Request_140CA0D30(aPath)));
    if (tResource.pObject->GetState() != 3)
        return nullptr;
    CelFile_140CA0D30* pFile = static_cast<CelFile_140CA0D30*>(sub_0000000140BB4BD0()->Allocate(tResource.pObject->nSize, 0x10));
    memcpy(pFile, tResource.pObject->pData, tResource.pObject->nSize);
    const unsigned int nCels = pFile->nDirections * pFile->nFrames;
    pFile->nFlags |= 2;
    for (unsigned int i = 0; i < nCels; ++i)
        reinterpret_cast<Cel_140CA0D30*>(reinterpret_cast<char*>(pFile) + pFile->aOffsets[static_cast<int>(i)])->nField18 = 0;
    return pFile;
}

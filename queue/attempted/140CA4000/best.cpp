// iblis: tls:exe
#include "D2Assert.h"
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
struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x000000014064AC10
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140BB4A70
    void Slot2() override;   // 0x0000000140BB4AB0
    void Slot3() override;   // 0x0000000140BB4B20
    void Free(void* pMemory) override;   // 0x0000000140BB4B60
    virtual void Slot5();   // 0x0000000140BB4BA0
};
extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

// The verified sub_0000000140BB4BD0, which the link inlined at some of its calls.
__forceinline IAllocator_415AEB00* GetAllocatorInlined()
{
    static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
    return s_pAllocator;
}
__forceinline void* AllocateInlined(unsigned long long nSize)
{
    return GetAllocatorInlined()->Allocate(nSize, 0x10);
}

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    String_140069D50(String_140069D50&& sOther);   // never called: the copies are elided
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Resource_140CA4000;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140CA4000
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140CA4000
{
    unsigned long long aWords[10];

    Function_140CA4000() { aWords[0] = 1; }
    ~Function_140CA4000()
    {
        Handler_140CA4000* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140CA4000*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140CA4000*>(this);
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
struct Handle_140CA4000
{
    Resource_140CA4000* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140CA4000(const Handle_140CA4000& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140CA4000()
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

struct Request_140CA4000;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_140CA4000 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_140CA4000& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_140CA4000 LoadNow(const Request_140CA4000& tRequest, int nMode)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_140CA4000
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140CA4000 tOnLoaded;           // 0xC0

    Request_140CA4000(const char* t) : sPath(t), nPriority(100) {}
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


__declspec(noalias) unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
__forceinline unsigned int HashText(const char* szText, unsigned int nHash)
{
    return *szText ? sub_00000001402C2400(szText + 1, (nHash ^ (unsigned char)*szText) * 0x1000193) : nHash;
}

// The hash of a path: in lower case, with forward slashes.
__forceinline unsigned long long HashPath(String_140069D50 sPath)
{
    char* const pEnd = sPath.pData + sPath.nSize;
    for (char* p = sPath.pData; p != pEnd; ++p)
    {
        const unsigned char nChar = static_cast<unsigned char>(*p);
        const unsigned char nLower = static_cast<unsigned char>(nChar - 'A') <= 25 ? nChar + 0x20 : nChar;
        *p = nLower == '\\' ? '/' : nLower;
    }
    const unsigned long long nHash = HashText(sPath.pData, static_cast<unsigned int>(sPath.nSize));
    return nHash;
}

// A tile as the file has it.
struct FileTile_140CA4000
{
    char unk0x00[0x54];
    int nRuntime54;                         // 0x54  0 in a file
    char unk0x58[4];
    int nRuntime5C;                         // 0x5C  0 in a file
};
// A tile in memory: the file's, with the library it came from.
struct Tile_140CA4000
{
    union
    {
        FileTile_140CA4000 tFile;           // 0x00
        struct
        {
            char unk0x00[0x58];
            void* pBlocks;                  // 0x58
        };
    };
    const char* szLibrary;                  // 0x60
    void* pRuntime68;                       // 0x68
    unsigned long long nLibrary;            // 0x70  the hash of the library's path
};
struct FileHeader_140CA4000
{
    unsigned int nVersion;                  // 0x000
    unsigned int nFlags;                    // 0x004
    char szName[0x104];                     // 0x008
    int nTiles;                             // 0x10C
    unsigned int nTilesOffset;              // 0x110
};
// The library in memory; its tiles follow it.
struct Library_140CA4000
{
    union
    {
        FileHeader_140CA4000 tFile;         // 0x000
        struct
        {
            unsigned int nVersion;          // 0x000
            unsigned int nFlags;            // 0x004
            char szName[0x104];             // 0x008
            int nTiles;                     // 0x10C
            Tile_140CA4000* pTiles;         // 0x110
        };
    };
};

// Turns a tile library as it was read into the one the game keeps, whose tiles hold pointers, asks for the high-definition file of
// the same name, and frees what was read.
// 0x0000000140CA4000
void sub_0000000140CA4000(FileHeader_140CA4000** ppFile, Library_140CA4000** ppLibrary, const char* szName)
{
    FileHeader_140CA4000* pFile = *ppFile;
    if (!(pFile->nFlags & 2))
        return;
    CopyText(pFile->szName, szName, sizeof(pFile->szName));
    for (int i = 0; i < pFile->nTiles; ++i)
    {
        const FileTile_140CA4000* pTile = reinterpret_cast<const FileTile_140CA4000*>(reinterpret_cast<const char*>(pFile) + pFile->nTilesOffset) + i;
        D2_ASSERT(!pTile->nRuntime54);
        D2_ASSERT(!pTile->nRuntime5C);
    }
    const unsigned long long nBytes = sizeof(Library_140CA4000) + pFile->nTiles * sizeof(Tile_140CA4000);
    for (int nOnce = 1; nOnce; --nOnce) {}
    Library_140CA4000* pLibrary = static_cast<Library_140CA4000*>(AllocateInlined(nBytes));
    Tile_140CA4000* pTiles = reinterpret_cast<Tile_140CA4000*>(pLibrary + 1);
    pLibrary->tFile = *pFile;
    pLibrary->pTiles = pTiles;
    for (int i = 0; i < pFile->nTiles; ++i)
    {
        Tile_140CA4000* pTile = &pTiles[i];
        pTile->tFile = reinterpret_cast<const FileTile_140CA4000*>(reinterpret_cast<const char*>(pFile) + pFile->nTilesOffset)[i];
        pTile->szLibrary = pLibrary->szName;
        pTile->nLibrary = HashPath(pLibrary->szName);
        pTile->pBlocks = nullptr;
        pTile->pRuntime68 = nullptr;
    }
    Loader_1407B9990* const pLoader = GetLoader();
    pLoader->LoadNow(Request_140CA4000(pLibrary->szName), 1);
    GetAllocatorInlined()->Free(*ppFile);
    *ppFile = nullptr;
    pLibrary->nFlags &= ~2u;
    pLibrary->nFlags |= 4;
    *ppLibrary = pLibrary;
}

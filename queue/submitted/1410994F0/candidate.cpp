// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

typedef void* (*AllocHook_141099CC0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_141099CC0 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_141099CC0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_0000000140614050() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline bool Drop() { const int n = Count()--; return n == 1; }
    __forceinline void Kill() { Destroy(0); Free_141099CC0(this); }
    __forceinline void Release() { if (Drop()) Kill(); }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
extern const char g_00000001417566F8[];   // 0x00000001417566F8

__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

// Holds a counted object.
template <class T>
struct Ref_141099CC0
{
    T* pShared;                             // 0x00

    __forceinline Ref_141099CC0() : pShared(nullptr) {}
    __forceinline Ref_141099CC0(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_141099CC0(const Ref_141099CC0& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_141099CC0()
    {
        T* const p = pShared;
        if (p && p->Drop())
            pShared->Kill();
    }
    __forceinline void Assign(T* p)
    {
        if (p == pShared)
            return;
        if (p)
            p->AddRef();
        T* const pOld = pShared;
        pShared = p;
        if (pOld)
            pOld->Release();
    }
};

// The characters of a shared text.
struct Text_141099CC0 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        if (nLength < 0)
            return *(const char* const*)aText;
        return aText;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
};
struct NoText_141099CC0 {};
struct Name_141099CC0
{
    __forceinline Name_141099CC0(NoText_141099CC0) {}
    __forceinline Name_141099CC0(const Name_141099CC0& t) : tText(t.tText) {}
    Ref_141099CC0<Text_141099CC0> tText;

    __forceinline const char* Data() const { const Text_141099CC0* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407E73C0(Data(), n, n); }
    __forceinline unsigned int Length() const { const Text_141099CC0* p = tText.pShared; if (p) return p->Length(); return 0; }
};
// A list of functions to call when the resource changes.
struct CallbackList_14109A160
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    void Call(void* pArgument);   // 0x000000014109A160
    __forceinline CallbackList_14109A160() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
template <class T> __forceinline void Swap_141099CC0(T& a, T& b) { const T t = a; a = b; b = t; }
template <class T>
struct Array_141099CC0
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    __forceinline Array_141099CC0() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline void Swap(Array_141099CC0& t) { Swap_141099CC0(pData, t.pData); Swap_141099CC0(nSize, t.nSize); Swap_141099CC0(nCapacity, t.nCapacity); }
};
// What a file of this kind holds: a list of counted objects and one more.
struct Contents_141099CC0
{
    Array_141099CC0<Shared_0000000140614050*> tItems;   // 0x00
    Shared_0000000140614050* pLast;         // 0x10

    __forceinline Contents_141099CC0() : pLast(nullptr) {}
    __forceinline bool IsEmpty() const { return !tItems.nSize && !pLast; }
    __forceinline void Swap(Contents_141099CC0& t) { tItems.Swap(t.tItems); Swap_141099CC0(pLast, t.pLast); }
};

__forceinline void* Allocate_141099CC0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}
struct Stream_141099CC0;
struct File_141099CC0;
struct Options_141099CC0;
extern const char g_00000001417BD0B8[];   // 0x00000001417BD0B8
extern int g_0000000141F64F2C;   // 0x0000000141F64F2C
struct __declspec(novtable) ResourceBase_141099CC0 : Shared_0000000140614050
{
    __forceinline ResourceBase_141099CC0() { *(const void**)this = g_00000001417BD0B8; }
};
// A resource; other code is told before and after its contents change.
struct __declspec(novtable) Resource_141099CC0 : ResourceBase_141099CC0
{
    virtual bool Read(Stream_141099CC0* pStream, unsigned int* pFlags);
    virtual bool Load(Stream_141099CC0* pStream, const File_141099CC0* pFile, const Options_141099CC0* pOptions);
    int n10;                                // 0x10: read from a global
    Contents_141099CC0 t18;                 // 0x18
    CallbackList_14109A160 tBefore;         // 0x30
    CallbackList_14109A160 tAfter;          // 0x48
    CallbackList_14109A160 t60;             // 0x60
    CallbackList_14109A160 t78;             // 0x78

    __forceinline bool IsEmpty() const { return t18.IsEmpty(); }
    __forceinline Resource_141099CC0() : n10(g_0000000141F64F2C) {}
};
__forceinline Resource_141099CC0* New_141099CC0()
{
    void* const pMemory = Allocate_141099CC0(sizeof(Resource_141099CC0), 8);
    return pMemory ? new (pMemory) Resource_141099CC0() : nullptr;
}

struct Value_141099CC0
{
    Ref_141099CC0<Resource_141099CC0> tResource;   // 0x00
    unsigned int nUsers;                    // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_141099CC0 : Shared_0000000140614050
{
    Link_141099CC0* pPrevious;              // 0x10
    Link_141099CC0* pNext;                  // 0x18

    __forceinline Link_141099CC0() : pPrevious(nullptr), pNext(nullptr) {}
};
struct __declspec(novtable) NodeBase_141099CC0 : Link_141099CC0
{
    __forceinline NodeBase_141099CC0() { *(const void**)this = g_00000001417566F8; }
};
struct __declspec(novtable) Node_141099CC0 : NodeBase_141099CC0
{
    Name_141099CC0 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_141099CC0 tValue;                 // 0x30

    __forceinline Node_141099CC0(const Name_141099CC0& tKeyIn, unsigned int nHashIn, const Value_141099CC0& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};


// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_1407E5650
{
    unsigned char aHeader[16];                // 0x00
    unsigned int nFlags;                      // 0x10, length in the low 30 bits
    unsigned char pad14[12];
    union                                     // 0x20
    {
        const char* pExternal;
        char aStorage[16];
    };

    int GetLength() const { return nFlags & 0x3FFFFFFF; }
    const char* GetData() const
    {
        const char* pText = aStorage;
        if (nFlags & 0x80000000)
            pText = pExternal;
        return pText;
    }
};

struct Text_1407E5650
{
    const TextBlock_1407E5650* pBlock;
};

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_1407E5650(const char* pB, const char* pA, int n)
{
    if (pA == pB)
        return true;
    if (*pA != *pB)
        return false;
    const __m128i* pBlockA = (const __m128i*)pA;
    const __unaligned __m128i* pBlockB = (const __unaligned __m128i*)pB;
    while (n >= 16)
    {
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) != 0xFFFF)
            return false;
        n -= 16;
        ++pBlockA;
        ++pBlockB;
    }
    if (n == 0)
        return true;
    return ~(_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) | (0xFFFFFFFFu << n)) == 0;
}

// Tells whether two shared strings hold the same text; a missing one equals an empty one.
// 0x00000001407E5650
static __declspec(noinline) bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB)
{
    const TextBlock_1407E5650* pA = tA.pBlock;
    const TextBlock_1407E5650* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_1407E5650(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}


struct Table_140F3DD50
{
    unsigned int nBuckets;                  // 0x00
    Ref_141099CC0<Link_141099CC0>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_141099CC0* Insert(const Name_141099CC0& tKey, const Value_141099CC0& tValue);   // 0x0000000140F3DD50
    __forceinline Node_141099CC0* FindNode(const Name_141099CC0& tKey) const
    {
        const unsigned long long nHash = tKey.Hash();
        Node_141099CC0* p = (Node_141099CC0*)pBuckets[nHash & (nBuckets - 1)].pShared;
        while (p && !(p->nHash == (unsigned int)nHash && sub_00000001407E5650((const Text_1407E5650&)p->tKey, (const Text_1407E5650&)tKey)))
            p = (Node_141099CC0*)p->pPrevious;
        return p;
    }
};

// A pack: only its path is read here.
struct Pack_141099CC0
{
    char pad00[0x18];
    Name_141099CC0 tPath;                    // 0x18
};
// Where a file is: in a pack, or on its own.
struct File_141099CC0
{
    Pack_141099CC0* pPack;                  // 0x00
    Name_141099CC0 tName;                    // 0x08
};
// The whole path of a file.
struct Path_141099CC0 : Name_141099CC0
{
    __forceinline Path_141099CC0(const File_141099CC0* pFile) : Name_141099CC0(NoText_141099CC0())
    {
        if (pFile->pPack)
        {
            tText.pShared = pFile->pPack->tPath.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
            Text_141099CC0* const pOther = pFile->tName.tText.pShared;
            const char* const sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_00000001407E5090((SharedRef_0000000140614050*)this, pOther->Data(), pOther->Length());
        }
        else
        {
            Text_141099CC0* const p = pFile->tName.tText.pShared;
            tText.pShared = p;
            if (p)
                p->AddRef();
        }
    }
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Section_141099CC0
{
    char aData[0x28];
    __forceinline void Lock() { EnterCriticalSection((CRITICAL_SECTION*)aData); }
    __forceinline void Unlock() { LeaveCriticalSection((CRITICAL_SECTION*)aData); }
};
struct Guard_141099CC0
{
    Section_141099CC0& t;
    __forceinline Guard_141099CC0(CRITICAL_SECTION* p) : t(*(Section_141099CC0*)p) { t.Lock(); }
    __forceinline ~Guard_141099CC0() { t.Unlock(); }
};
// noalias is non-original: the link saw that the function keeps no pointer to its result.
__declspec(noalias) Ref_141099CC0<Resource_141099CC0> sub_00000001410D9360(Stream_141099CC0* pStream, const File_141099CC0* pFile, const Options_141099CC0* pOptions);   // 0x00000001410D9360
// A value as the table keeps it, without the counting.
struct Entry_141099CC0 { Resource_141099CC0* pResource; unsigned int nUsers; };
struct Manager_141099CC0
{
    Stream_141099CC0* pStream;                // 0x00
};
struct Flags_141099CC0
{
    bool bReload;                           // 0x00: load again even if the resource is there
    bool bKeepEmpty;                        // 0x01
};
// What the caller learns about the load.
struct Report_141099CC0
{
    Resource_141099CC0* pResource;          // 0x00
    bool bDone;                             // 0x08
    float fProgress;                        // 0x0C

    __forceinline void Set(Resource_141099CC0* p) { pResource = p; bDone = true; fProgress = 1.0f; }
};
struct Handler_141099CC0
{
    const void* pVtbl;                      // 0x00
    char aSection[0x28];                    // 0x08
    Table_140F3DD50 tTable;                 // 0x30

    __forceinline CRITICAL_SECTION* Section() { return (CRITICAL_SECTION*)aSection; }
    // Finds the entry whose contents need replacing. Any other case is settled here: the resource that is there is used, or the new one is entered.
    __forceinline Value_141099CC0* Enter(const Name_141099CC0& tPath, Ref_141099CC0<Resource_141099CC0>& tNew, bool bReload)
    {
        Node_141099CC0* const pNode = tTable.FindNode(tPath);
        Value_141099CC0* pValue;
        if (pNode && (pValue = &pNode->tValue) != nullptr)
        {
            ++pValue->nUsers;
            if (!bReload)
            {
                tNew.Assign(pValue->tResource.pShared);
                return nullptr;
            }
            return pValue;
        }
        // The entry's value, whose reference is taken and given back here: Insert only reads it.
        Entry_141099CC0 tEntry;
        tEntry.pResource = tNew.pShared;
        if (tNew.pShared)
            tNew.pShared->AddRef();
        tEntry.nUsers = 1;
        tTable.Insert(tPath, (const Value_141099CC0&)tEntry);
        if (tNew.pShared && tNew.pShared->Drop())
            tNew.pShared->Kill();
        return nullptr;
    }
    Resource_141099CC0* Load(Manager_141099CC0* pManager, void* pUnused, const File_141099CC0* pFile, const Flags_141099CC0* pFlags, const Options_141099CC0* pOptions, Report_141099CC0* pReport);
};

// Finds the resource of a file, or loads it. When it was there already, it gets the new contents and keeps its place.
// 0x00000001410994F0
Resource_141099CC0* Handler_141099CC0::Load(Manager_141099CC0* pManager, void* pUnused, const File_141099CC0* pFile, const Flags_141099CC0* pFlags, const Options_141099CC0* pOptions, Report_141099CC0* pReport)
{
    const Path_141099CC0 tPath(pFile);
    if (tPath.IsEmpty())
        return nullptr;
    bool bReload = pFlags->bReload;
    if (!bReload)
    {
        Guard_141099CC0 tGuard(Section());
        Node_141099CC0* const pNode = tTable.FindNode(tPath);
        if (pNode)
        {
            if (Value_141099CC0* const pValue = &pNode->tValue)
            {
                Resource_141099CC0* const p = pValue->tResource.pShared;
                if (p && !p->IsEmpty())
                {
                    ++pValue->nUsers;
                    return p;
                }
                bReload = true;
            }
        }
    }
    Ref_141099CC0<Resource_141099CC0> tNew = sub_00000001410D9360(pManager->pStream, pFile, pOptions);
    if (!tNew.pShared && pFlags->bKeepEmpty)
        tNew.Assign(New_141099CC0());
    if (!tNew.pShared)
    {
        if (pReport)
            pReport->Set(nullptr);
        return nullptr;
    }
    {
        Ref_141099CC0<Resource_141099CC0> tOld;
        bool bSwapped = false;
        {
            Guard_141099CC0 tGuard(Section());
            if (Value_141099CC0* const pValue = Enter(tPath, tNew, bReload))
            {
                tOld.Assign(pValue->tResource.pShared);
                if (!tOld.pShared->IsEmpty() || !tNew.pShared->IsEmpty())
                {
                    tOld.pShared->tBefore.Call(tOld.pShared);
                    tOld.pShared->t18.Swap(tNew.pShared->t18);
                    bSwapped = true;
                }
            }
        }
        if (tOld.pShared)
        {
            if (bSwapped)
                tOld.pShared->tAfter.Call(tOld.pShared);
            tNew.Assign(tOld.pShared);
        }
        if (pReport)
            pReport->Set(tNew.pShared);
    }
    return tNew.pShared;
}

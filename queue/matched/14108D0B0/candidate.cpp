// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

typedef void* (*AllocHook_14108D880)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_14108D880 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_14108D880(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

template <class T> __forceinline void Swap_14108D880(T& a, T& b) { const T t = a; a = b; b = t; }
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
    __forceinline void Kill() { Destroy(0); Free_14108D880(this); }
    __forceinline void Release() { if (Drop()) Kill(); }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
extern const char g_00000001417566F8[];   // 0x00000001417566F8

__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

struct NoText_14108D880 {};
// Holds a counted object.
template <class T>
struct Ref_14108D880
{
    T* pShared;                             // 0x00

    __forceinline Ref_14108D880() : pShared(nullptr) {}
    __forceinline Ref_14108D880(T* p, NoText_14108D880) : pShared(p) {}   // takes a reference over
    __forceinline Ref_14108D880(NoText_14108D880) {}          // left for a callee to fill in
    __forceinline Ref_14108D880(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_14108D880(const Ref_14108D880& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_14108D880()
    {
        if (pShared)
            pShared->Release();
    }
    __forceinline void Assign(T* p)
    {
        if (p == pShared)
            return;
        if (p)
            p->AddRef();
        const Ref_14108D880 tOld(pShared, NoText_14108D880());
        pShared = p;
    }
};

// The characters of a shared text.
struct Text_14108D880 : Shared_0000000140614050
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
struct TextRef_14108D880
{
    Text_14108D880* pShared;                // 0x00

    __forceinline TextRef_14108D880() : pShared(nullptr) {}
    __forceinline TextRef_14108D880(const TextRef_14108D880& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~TextRef_14108D880()
    {
        Text_14108D880* const p = pShared;
        if (p && p->Drop())
            pShared->Kill();
    }
};
struct Name_14108D880
{
    __forceinline Name_14108D880(NoText_14108D880) {}
    __forceinline Name_14108D880(const Name_14108D880& t) : tText(t.tText) {}
    TextRef_14108D880 tText;

    __forceinline const char* Data() const { const Text_14108D880* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407E73C0(Data(), n, n); }
    __forceinline unsigned int Length() const { const Text_14108D880* p = tText.pShared; if (p) return p->Length(); return 0; }
};
// A list of functions to call when the resource changes.
struct CallbackList_14108DCF0
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    void sub_000000014108DCF0(void* pArgument);   // 0x000000014108DCF0
    __forceinline CallbackList_14108DCF0() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
template <class T>
struct Array_14108D880
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    __forceinline Array_14108D880() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline void Swap(Array_14108D880& t) { Swap_14108D880(pData, t.pData); Swap_14108D880(nSize, t.nSize); Swap_14108D880(nCapacity, t.nCapacity); }
};
__forceinline void* Allocate_14108D880(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}
// One entry of the resource's table; its own type is known only where it is destroyed.
struct Entry_14104EAC0;
extern const char g_00000001417BC250[];   // 0x00000001417BC250
struct __declspec(novtable) ResourceBase_14108D880 : Shared_0000000140614050
{
    __forceinline ResourceBase_14108D880() { *(const void**)this = g_00000001417BC250; }
};
struct Head_14108D880
{
    union
    {
        struct { int n10, n14; };           // 0x00, 0x04
        unsigned long long q00;             // both at once
    };
    __forceinline Head_14108D880() : q00(0) {}
};
// A resource with a table of entries; other code is told before and after its contents change.
struct __declspec(novtable) Resource_14108D880 : ResourceBase_14108D880
{
    Head_14108D880 t10;                     // 0x10
    Array_14108D880<Entry_14104EAC0> t18;   // 0x18
    CallbackList_14108DCF0 tBefore;         // 0x28
    CallbackList_14108DCF0 tAfter;          // 0x40

    __forceinline Resource_14108D880() {}
    __forceinline bool IsEmpty() const { return t18.nSize == 0; }
};
__forceinline Resource_14108D880* New_14108D880()
{
    void* const pMemory = Allocate_14108D880(sizeof(Resource_14108D880), 8);
    return pMemory ? new (pMemory) Resource_14108D880() : nullptr;
}

struct Value_14108D880
{
    Ref_14108D880<Resource_14108D880> tResource;   // 0x00
    unsigned int nUsers;                    // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_14108D880 : Shared_0000000140614050
{
    Link_14108D880* pPrevious;              // 0x10
    Link_14108D880* pNext;                  // 0x18

    __forceinline Link_14108D880() : pPrevious(nullptr), pNext(nullptr) {}
};
struct __declspec(novtable) NodeBase_14108D880 : Link_14108D880
{
    __forceinline NodeBase_14108D880() { *(const void**)this = g_00000001417566F8; }
};
struct __declspec(novtable) Node_14108D880 : NodeBase_14108D880
{
    Name_14108D880 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_14108D880 tValue;                 // 0x30

    __forceinline Node_14108D880(const Name_14108D880& tKeyIn, unsigned int nHashIn, const Value_14108D880& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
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
    Ref_14108D880<Link_14108D880>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_14108D880* Insert(const Name_14108D880& tKey, const Value_14108D880& tValue);   // 0x0000000140F3DD50
    __forceinline Node_14108D880* FindNode(const Name_14108D880& tKey) const
    {
        const unsigned long long nHash = tKey.Hash();
        Node_14108D880* p = (Node_14108D880*)pBuckets[nHash & (nBuckets - 1)].pShared;
        while (p && !(p->nHash == (unsigned int)nHash && sub_00000001407E5650((const Text_1407E5650&)p->tKey, (const Text_1407E5650&)tKey)))
            p = (Node_14108D880*)p->pPrevious;
        return p;
    }
};

// A pack: only its path is read here.
struct Pack_14108D880
{
    char pad00[0x18];
    Name_14108D880 tPath;                    // 0x18
};
// Where a file is: in a pack, or on its own.
struct File_14108D880
{
    Pack_14108D880* pPack;                  // 0x00
    Name_14108D880 tName;                    // 0x08
};
// The whole path of a file.
struct Path_14108D880 : Name_14108D880
{
    __forceinline Path_14108D880(const File_14108D880* pFile) : Name_14108D880(NoText_14108D880())
    {
        if (pFile->pPack)
        {
            tText.pShared = pFile->pPack->tPath.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
            Text_14108D880* const pOther = pFile->tName.tText.pShared;
            const char* const sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_00000001407E5090((SharedRef_0000000140614050*)this, pOther->Data(), pOther->Length());
        }
        else
        {
            Text_14108D880* const p = pFile->tName.tText.pShared;
            tText.pShared = p;
            if (p)
                p->AddRef();
        }
    }
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Section_14108D880
{
    char aData[0x28];
    __forceinline void Lock() { EnterCriticalSection((CRITICAL_SECTION*)aData); }
    __forceinline void Unlock() { LeaveCriticalSection((CRITICAL_SECTION*)aData); }
};
struct Guard_14108D880
{
    Section_14108D880& t;
    __forceinline Guard_14108D880(CRITICAL_SECTION* p) : t(*(Section_14108D880*)p) { t.Lock(); }
    __forceinline ~Guard_14108D880() { t.Unlock(); }
};
struct Stream_14108D880;
struct Options_14108D880;
struct Loader_14108D880;
struct Shared_1415D86E0;                   // the loader as its counted base
extern Shared_1415D86E0* g_0000000141EBBCE8;   // 0x0000000141EBBCE8
// An argument that says nothing but its type.
struct Tag_14108D880 {};
struct Target_1410D8860;
struct Result_1410D8860;
struct Path_1410D8860;
// Builds the loaded resource in *pOut and returns pOut.
Result_1410D8860* sub_00000001410D8860(Target_1410D8860* pTarget, Result_1410D8860* pOut, void* pArg, const Path_1410D8860* pPath, void* pArg5, void* pArg6);   // 0x00000001410D8860
// A value as the table keeps it, without the counting.
struct Entry_14108D880 { Resource_14108D880* pResource; unsigned int nUsers; };
struct Manager_14108D880
{
    Stream_14108D880* pStream;                // 0x00
};
struct Flags_14108D880
{
    bool bReload;                           // 0x00: load again even if the resource is there
    bool bKeepEmpty;                        // 0x01
};
// What the caller learns about the load.
struct Report_14108D880
{
    Resource_14108D880* pResource;          // 0x00
    bool bDone;                             // 0x08
    float fProgress;                        // 0x0C

    __forceinline void Set(Resource_14108D880* p) { pResource = p; bDone = true; fProgress = 1.0f; }
};
struct Handler_14108D880
{
    const void* pVtbl;                      // 0x00
    char aSection[0x28];                    // 0x08
    Table_140F3DD50 tTable;                 // 0x30

    __forceinline CRITICAL_SECTION* Section() { return (CRITICAL_SECTION*)aSection; }
    // Finds the entry whose contents need replacing. Any other case is settled here: the resource that is there is used, or the new one is entered.
    __forceinline Value_14108D880* Enter(const Name_14108D880& tPath, Ref_14108D880<Resource_14108D880>& tNew, bool bReload)
    {
        Node_14108D880* const pNode = tTable.FindNode(tPath);
        Value_14108D880* pValue;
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
        Entry_14108D880 tEntry;
        Resource_14108D880* const pNew = tNew.pShared;
        tEntry.pResource = pNew;
        if (pNew)
            pNew->AddRef();
        tEntry.nUsers = 1;
        tTable.Insert(tPath, (const Value_14108D880&)tEntry);
        if (pNew)
            pNew->Release();
        return nullptr;
    }
    Resource_14108D880* Load(Manager_14108D880* pManager, void* pUnused, const File_14108D880* pFile, const Flags_14108D880* pFlags, const Options_14108D880* pOptions, Report_14108D880* pReport);
};

// Finds the resource of a file, or loads it. When it was there already, it gets the new contents and keeps its place.
// 0x000000014108D0B0
Resource_14108D880* Handler_14108D880::Load(Manager_14108D880* pManager, void* pUnused, const File_14108D880* pFile, const Flags_14108D880* pFlags, const Options_14108D880* pOptions, Report_14108D880* pReport)
{
    const Path_14108D880 tPath(pFile);
    if (tPath.IsEmpty())
        return nullptr;
    bool bReload = pFlags->bReload;
    if (!bReload)
    {
        Guard_14108D880 tGuard(Section());
        Node_14108D880* const pNode = tTable.FindNode(tPath);
        if (pNode)
        {
            if (Value_14108D880* const pValue = &pNode->tValue)
            {
                Resource_14108D880* const p = pValue->tResource.pShared;
                if (p && !p->IsEmpty())
                {
                    ++pValue->nUsers;
                    return p;
                }
                bReload = true;
            }
        }
    }
    Tag_14108D880 tTag;
    Ref_14108D880<Resource_14108D880> tNew{NoText_14108D880()};
    sub_00000001410D8860((Target_1410D8860*)g_0000000141EBBCE8, (Result_1410D8860*)&tNew, pManager->pStream, (const Path_1410D8860*)pFile, &tTag, (void*)pOptions);
    if (!tNew.pShared && pFlags->bKeepEmpty)
        tNew.Assign(New_14108D880());
    if (!tNew.pShared)
    {
        if (pReport)
            pReport->Set(nullptr);
        return nullptr;
    }
    {
        Ref_14108D880<Resource_14108D880> tOld;
        bool bSwapped = false;
        {
            Guard_14108D880 tGuard(Section());
            if (Value_14108D880* const pValue = Enter(tPath, tNew, bReload))
            {
                tOld.Assign(pValue->tResource.pShared);
                if (!tOld.pShared->IsEmpty() || !tNew.pShared->IsEmpty())
                {
                    tOld.pShared->tBefore.sub_000000014108DCF0(tOld.pShared);
                    bSwapped = true;
                    Swap_14108D880(tOld.pShared->t10.n10, tNew.pShared->t10.n10);
                    Swap_14108D880(tOld.pShared->t10.n14, tNew.pShared->t10.n14);
                    tOld.pShared->t18.Swap(tNew.pShared->t18);
                }
            }
        }
        if (tOld.pShared)
        {
            if (bSwapped)
                tOld.pShared->tAfter.sub_000000014108DCF0(tOld.pShared);
            tNew.Assign(tOld.pShared);
        }
        if (pReport)
            pReport->Set(tNew.pShared);
        return tNew.pShared;
    }
}

// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1410095B0(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    int n0C;                                // 0x0C
    __forceinline Shared_00000001405A5060() { Count().store(0, std::memory_order_relaxed); n0C = 0; }

    __forceinline std::atomic<int>& Count() { return *(std::atomic<int>*)&nRefs; }
    __forceinline void AddRef() { ++Count(); }
    __forceinline bool Drop() { const int n = Count()--; return n == 1; }
    __forceinline void Kill() { Destroy(0); Free_1410095B0(this); }
    __forceinline void Release() { if (Drop()) Kill(); }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
extern const char g_00000001416695D0[];   // 0x00000001416695D0

__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

struct NoText_1410095B0 {};
// Holds a counted object.
template <class T>
struct Ref_1410095B0
{
    T* pShared;                             // 0x00

    __forceinline Ref_1410095B0(NoText_1410095B0) {}          // left for a callee to fill in
    __forceinline Ref_1410095B0(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_1410095B0(const Ref_1410095B0& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_1410095B0()
    {
        T* const p = pShared;
        if (p)
            p->Release();
    }
    __forceinline void Clear()
    {
        T* const pOld = pShared;
        pShared = nullptr;
        if (pOld && pOld->Drop())
            pOld->Kill();
    }
};

// The characters of a shared text.
struct Text_1410095B0 : Shared_00000001405A5060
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
struct Name_1410095B0
{
    __forceinline Name_1410095B0(NoText_1410095B0 t) : tText(t) {}
    __forceinline Name_1410095B0(const Name_1410095B0& t) : tText(t.tText) {}
    Ref_1410095B0<Text_1410095B0> tText;

    __forceinline const char* Data() const { const Text_1410095B0* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407762A0(Data(), n, n); }
    __forceinline unsigned int Length() const { const Text_1410095B0* p = tText.pShared; if (p) return p->Length(); return 0; }
};
// A list of functions to call when the resource changes.
struct CallbackList_141009A20
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    void sub_0000000141009A20(void* pArgument);   // 0x0000000141009A20
    __forceinline CallbackList_141009A20() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
// One entry of the resource's table; its own type is known only where it is destroyed.
struct Entry_140FCA7F0;
void sub_0000000140FCA7F0(Entry_140FCA7F0* pEntries, int nUnused, int nCount);   // 0x0000000140FCA7F0
template <class T> __forceinline void Swap_1410095B0(T& a, T& b) { const T t = a; a = b; b = t; }
template <class T>
struct Array_1410095B0
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    __forceinline void Clear() { sub_0000000140FCA7F0(pData, 0, nSize); nSize = 0; }
    __forceinline void Swap(Array_1410095B0& t) { Swap_1410095B0(pData, t.pData); Swap_1410095B0(nSize, t.nSize); Swap_1410095B0(nCapacity, t.nCapacity); }
};
// A resource with a table of entries; other code is told before and after its contents change.
struct __declspec(novtable) Resource_1410095B0 : Shared_00000001405A5060
{
    int n10;                                // 0x10
    int n14;                                // 0x14
    Array_1410095B0<Entry_140FCA7F0> t18;    // 0x18
    CallbackList_141009A20 tBefore;         // 0x28
    CallbackList_141009A20 tAfter;          // 0x40

    __forceinline void Clear()
    {
        n10 = 0;
        n14 = 0;
        t18.Clear();
    }
};
struct Value_1410095B0
{
    Ref_1410095B0<Resource_1410095B0> tResource;   // 0x00
    unsigned int nUsers;                    // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_1410095B0 : Shared_00000001405A5060
{
    Link_1410095B0* pPrevious;              // 0x10
    Link_1410095B0* pNext;                  // 0x18

    __forceinline Link_1410095B0() : pPrevious(nullptr), pNext(nullptr) {}
};
struct __declspec(novtable) NodeBase_1410095B0 : Link_1410095B0
{
    __forceinline NodeBase_1410095B0() { *(const void**)this = g_00000001416695D0; }
};
struct __declspec(novtable) Node_1410095B0 : NodeBase_1410095B0
{
    Name_1410095B0 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_1410095B0 tValue;                 // 0x30

    __forceinline Node_1410095B0(const Name_1410095B0& tKeyIn, unsigned int nHashIn, const Value_1410095B0& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_1410095B0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_140774530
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

struct Text_140774530
{
    const TextBlock_140774530* pBlock;
};

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_140774530(const char* pB, const char* pA, int n)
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
// 0x0000000140774530
static __declspec(noinline) bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB)
{
    const TextBlock_140774530* pA = tA.pBlock;
    const TextBlock_140774530* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_140774530(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

struct Table_1410095B0
{
    unsigned int nBuckets;                  // 0x00
    Ref_1410095B0<Link_1410095B0>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __forceinline Node_1410095B0* FindNode(const Name_1410095B0& tKey) const
    {
        const unsigned long long nHash = tKey.Hash();
        Node_1410095B0* p = (Node_1410095B0*)pBuckets[nHash & (nBuckets - 1)].pShared;
        while (p && !(p->nHash == (unsigned int)nHash && sub_0000000140774530((const Text_140774530&)p->tKey, (const Text_140774530&)tKey)))
            p = (Node_1410095B0*)p->pPrevious;
        return p;
    }
};

// A pack: only its path is read here.
struct Pack_1410095B0
{
    char pad00[0x18];
    Name_1410095B0 tPath;                    // 0x18
};
// Where a file is: in a pack, or on its own.
struct File_1410095B0
{
    Pack_1410095B0* pPack;                  // 0x00
    Name_1410095B0 tName;                    // 0x08
};
// The whole path of a file.
struct Path_1410095B0 : Name_1410095B0
{
    __forceinline Path_1410095B0(const File_1410095B0* pFile) : Name_1410095B0(NoText_1410095B0())
    {
        if (pFile->pPack)
        {
            tText.pShared = pFile->pPack->tPath.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
            Text_1410095B0* const pOther = pFile->tName.tText.pShared;
            const char* const sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_0000000140773F70((SharedRef_00000001405A5060*)this, pOther->Data(), pOther->Length());
        }
        else
        {
            tText.pShared = pFile->tName.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
        }
    }
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Section_1410095B0
{
    char aData[0x28];
    __forceinline void Lock() { EnterCriticalSection((CRITICAL_SECTION*)aData); }
    __forceinline void Unlock() { LeaveCriticalSection((CRITICAL_SECTION*)aData); }
};
struct Guard_1410095B0
{
    Section_1410095B0& t;
    __forceinline Guard_1410095B0(CRITICAL_SECTION* p) : t(*(Section_1410095B0*)p) { t.Lock(); }
    __forceinline ~Guard_1410095B0() { t.Unlock(); }
};
struct Stream_1410095B0;
struct Options_1410095B0
{
    bool b0, b1, b2, b3;                    // all set at once: only the third is true
};
// Two arguments that say nothing but their type.
struct Tag_1410095B0 {};
struct Report_1410095B0 {};
struct Loader_1410095B0;
struct Shared_141549EC0;                   // the loader as its counted base
extern Shared_141549EC0* g_0000000141DCC918;   // 0x0000000141DCC918
// Builds the loaded resource in *pOut and returns pOut; written out like this so that every argument is in the list.
Ref_1410095B0<Resource_1410095B0>* sub_00000001410546A0(Loader_1410095B0* pLoader, Ref_1410095B0<Resource_1410095B0>* pOut, Stream_1410095B0* pStream, const Path_1410095B0* pPath, Tag_1410095B0 tTag, const Report_1410095B0* pReport, const Options_1410095B0* pOptions);   // 0x00000001410546A0
struct Manager_1410095B0
{
    Stream_1410095B0* pStream;               // 0x00
};
__forceinline void Load_1410095B0(Loader_1410095B0* pLoader, Ref_1410095B0<Resource_1410095B0>* pOut, Stream_1410095B0* pStream, const File_1410095B0* pFile, const Report_1410095B0& tReport, const Options_1410095B0& tOptions)
{
    Tag_1410095B0 tTag{};
    const Path_1410095B0 tWhole(pFile);
    sub_00000001410546A0(pLoader, pOut, pStream, &tWhole, tTag, &tReport, &tOptions);
}
struct Handler_1410095B0
{
    const void* pVtbl;                      // 0x00
    char aSection[0x28];                    // 0x08
    Table_1410095B0 tTable;                 // 0x30

    __forceinline CRITICAL_SECTION* Section() { return (CRITICAL_SECTION*)aSection; }
    __forceinline const Value_1410095B0* FindLocked(const Name_1410095B0& tName)
    {
        const Guard_1410095B0 tGuard(Section());
        Node_1410095B0* const p = tTable.FindNode(tName);
        if (!p)
            return nullptr;
        return &p->tValue;
    }

    void Reload(Manager_1410095B0* pManager, const File_1410095B0* pFile);
};

// Loads a file again and gives the resource that is in use its new contents.
// 0x00000001410095B0
void Handler_1410095B0::Reload(Manager_1410095B0* pManager, const File_1410095B0* pFile)
{
    if (pFile->tName.IsEmpty())
        return;
    const Path_1410095B0 tPath(pFile);
    if (!FindLocked(tPath))
        return;
    Loader_1410095B0* const pLoader = (Loader_1410095B0*)g_0000000141DCC918;
    Report_1410095B0 tReport;
    Options_1410095B0 tOptions;
    *(int*)&tOptions = 0x10000;
    Ref_1410095B0<Resource_1410095B0> tNew{NoText_1410095B0()};
    Load_1410095B0(pLoader, &tNew, pManager->pStream, pFile, tReport, tOptions);
    Guard_1410095B0 tGuard(Section());
    Node_1410095B0* pNode = tTable.FindNode(tPath);
    if (pNode)
    {
        if (Value_1410095B0* const pValue = &pNode->tValue)
        {
            Ref_1410095B0<Resource_1410095B0> tOld = pValue->tResource;
            tOld.pShared->tBefore.sub_0000000141009A20(tOld.pShared);
            if (tNew.pShared)
            {
                Swap_1410095B0(tOld.pShared->n10, tNew.pShared->n10);
                Swap_1410095B0(tOld.pShared->n14, tNew.pShared->n14);
                tOld.pShared->t18.Swap(tNew.pShared->t18);
            }
            else
                tOld.pShared->Clear();
            tOld.pShared->tAfter.sub_0000000141009A20(tOld.pShared);
        }
    }
}

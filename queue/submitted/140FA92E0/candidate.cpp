// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

typedef void* (*AllocHook_140FA92E0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140FA92E0 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FA92E0(void* p)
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
    __forceinline void Kill() { Destroy(0); Free_140FA92E0(this); }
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
struct Ref_140FA92E0
{
    T* pShared;                             // 0x00

    __forceinline Ref_140FA92E0() : pShared(nullptr) {}
    __forceinline Ref_140FA92E0(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_140FA92E0(const Ref_140FA92E0& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_140FA92E0()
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
    __forceinline void Clear()
    {
        T* const pOld = pShared;
        pShared = nullptr;
        if (pOld && pOld->Drop())
            pOld->Kill();
    }
};

// The characters of a shared text.
struct Text_140FA92E0 : Shared_0000000140614050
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
struct NoText_140FA92E0 {};
struct Name_140FA92E0
{
    __forceinline Name_140FA92E0(NoText_140FA92E0) {}
    __forceinline Name_140FA92E0(const Name_140FA92E0& t) : tText(t.tText) {}
    Ref_140FA92E0<Text_140FA92E0> tText;

    __forceinline const char* Data() const { const Text_140FA92E0* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407E73C0(Data(), n, n); }
    __forceinline unsigned int Length() const { const Text_140FA92E0* p = tText.pShared; if (p) return p->Length(); return 0; }
};
// A list of functions to call when the resource changes.
struct CallbackList_140FAA3F0
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    void Call(void* pArgument);             // 0x0000000140FAA3F0
    __forceinline CallbackList_140FAA3F0() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
struct Resource_140FA92E0;
struct Object_0000000140FAA080;             // both names stand for the resource
void sub_0000000140FAA080(Object_0000000140FAA080* pObject);   // 0x0000000140FAA080
struct Object;
void sub_0000000140FAA100(Object* left, Object* right);   // 0x0000000140FAA100
// A resource of 0xC0 bytes that is built, emptied and swapped elsewhere; other code is told before and after its contents change.
struct __declspec(novtable) Resource_140FA92E0 : Shared_0000000140614050
{
    CallbackList_140FAA3F0 tBefore;         // 0x10
    CallbackList_140FAA3F0 tAfter;          // 0x28
    char unk0x40[0x30];                     // 0x40
    void* pItems;                           // 0x70
    char unk0x78[0x48];                     // 0x78

    __forceinline bool IsEmpty() const { return !pItems; }

    __forceinline void Take(Resource_140FA92E0* p)
    {
        if (p)
            sub_0000000140FAA100((Object*)this, (Object*)p);
        else
            sub_0000000140FAA080((Object_0000000140FAA080*)this);
    }
};
Resource_140FA92E0* sub_0000000140FA9E90(void* pMemory);   // 0x0000000140FA9E90
struct Value_140FA92E0
{
    Ref_140FA92E0<Resource_140FA92E0> tResource;   // 0x00
    unsigned int nUsers;                    // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140FA92E0 : Shared_0000000140614050
{
    Link_140FA92E0* pPrevious;              // 0x10
    Link_140FA92E0* pNext;                  // 0x18

    __forceinline Link_140FA92E0() : pPrevious(nullptr), pNext(nullptr) {}
};
struct __declspec(novtable) NodeBase_140FA92E0 : Link_140FA92E0
{
    __forceinline NodeBase_140FA92E0() { *(const void**)this = g_00000001417566F8; }
};
struct __declspec(novtable) Node_140FA92E0 : NodeBase_140FA92E0
{
    Name_140FA92E0 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140FA92E0 tValue;                 // 0x30

    __forceinline Node_140FA92E0(const Name_140FA92E0& tKeyIn, unsigned int nHashIn, const Value_140FA92E0& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140FA92E0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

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
    Ref_140FA92E0<Link_140FA92E0>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_140FA92E0* Insert(const Name_140FA92E0& tKey, const Value_140FA92E0& tValue);   // 0x0000000140F3DD50
    __forceinline Node_140FA92E0* FindNode(const Name_140FA92E0& tKey) const
    {
        const unsigned long long nHash = tKey.Hash();
        Node_140FA92E0* p = (Node_140FA92E0*)pBuckets[nHash & (nBuckets - 1)].pShared;
        while (p && !(p->nHash == (unsigned int)nHash && sub_00000001407E5650((const Text_1407E5650&)p->tKey, (const Text_1407E5650&)tKey)))
            p = (Node_140FA92E0*)p->pPrevious;
        return p;
    }
};

// A pack: only its path is read here.
struct Pack_140FA92E0
{
    char pad00[0x18];
    Name_140FA92E0 tPath;                    // 0x18
};
// Where a file is: in a pack, or on its own.
struct File_140FA92E0
{
    Pack_140FA92E0* pPack;                  // 0x00
    Name_140FA92E0 tName;                    // 0x08
};
// The whole path of a file.
struct Path_140FA92E0 : Name_140FA92E0
{
    __forceinline Path_140FA92E0(const File_140FA92E0* pFile) : Name_140FA92E0(NoText_140FA92E0())
    {
        if (pFile->pPack)
        {
            tText.pShared = pFile->pPack->tPath.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
            Text_140FA92E0* const pOther = pFile->tName.tText.pShared;
            const char* const sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_00000001407E5090((SharedRef_0000000140614050*)this, pOther->Data(), pOther->Length());
        }
        else
        {
            Text_140FA92E0* const p = pFile->tName.tText.pShared;
            tText.pShared = p;
            if (p)
                p->AddRef();
        }
    }
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Section_140FA92E0
{
    char aData[0x28];
    __forceinline void Lock() { EnterCriticalSection((CRITICAL_SECTION*)aData); }
    __forceinline void Unlock() { LeaveCriticalSection((CRITICAL_SECTION*)aData); }
};
struct Guard_140FA92E0
{
    Section_140FA92E0& t;
    __forceinline Guard_140FA92E0(CRITICAL_SECTION* p) : t(*(Section_140FA92E0*)p) { t.Lock(); }
    __forceinline ~Guard_140FA92E0() { t.Unlock(); }
};
struct Stream_140FA92E0;
struct Options_140FA92E0;
bool sub_0000000140FA89C0(Stream_140FA92E0* pStream, const File_140FA92E0* pFile, Resource_140FA92E0* pResource, const Options_140FA92E0* pOptions);   // 0x0000000140FA89C0
// A value as the table keeps it, without the counting.
struct Entry_140FA92E0 { Resource_140FA92E0* pResource; unsigned int nUsers; };
struct Manager_140FA92E0
{
    Stream_140FA92E0* pStream;                // 0x00
};
struct Flags_140FA92E0
{
    bool bReload;                           // 0x00: load again even if the resource is there
    bool bKeepEmpty;                        // 0x01
};
// What the caller learns about the load.
struct Report_140FA92E0
{
    Resource_140FA92E0* pResource;          // 0x00
    bool bDone;                             // 0x08
    float fProgress;                        // 0x0C

    __forceinline void Set(Resource_140FA92E0* p) { pResource = p; bDone = true; fProgress = 1.0f; }
};
__forceinline Resource_140FA92E0* New_140FA92E0()
{
    void* const pMemory = Allocate_140FA92E0(sizeof(Resource_140FA92E0), 8);
    return pMemory ? sub_0000000140FA9E90(pMemory) : nullptr;
}
struct Handler_140FA92E0
{
    const void* pVtbl;                      // 0x00
    char aSection[0x28];                    // 0x08
    Table_140F3DD50 tTable;                 // 0x30

    __forceinline CRITICAL_SECTION* Section() { return (CRITICAL_SECTION*)aSection; }
    // Finds the entry whose contents need replacing. Any other case is settled here: the resource that is there is used, or the new one is entered.
    __forceinline Value_140FA92E0* Enter(const Name_140FA92E0& tPath, Resource_140FA92E0* pNew, Ref_140FA92E0<Resource_140FA92E0>& tNew, bool bReload)
    {
        Node_140FA92E0* const pNode = tTable.FindNode(tPath);
        Value_140FA92E0* pValue;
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
        Entry_140FA92E0 tEntry;
        tEntry.pResource = pNew;
        pNew->AddRef();
        tEntry.nUsers = 1;
        tTable.Insert(tPath, (const Value_140FA92E0&)tEntry);
        pNew->Release();
        return nullptr;
    }
    Resource_140FA92E0* Load(Manager_140FA92E0* pManager, void* pUnused, const File_140FA92E0* pFile, const Flags_140FA92E0* pFlags, const Options_140FA92E0* pOptions, Report_140FA92E0* pReport);
};

// Finds the resource of a file, or loads it. When it was there already, it gets the new contents and keeps its place.
// 0x0000000140FA92E0
Resource_140FA92E0* Handler_140FA92E0::Load(Manager_140FA92E0* pManager, void* pUnused, const File_140FA92E0* pFile, const Flags_140FA92E0* pFlags, const Options_140FA92E0* pOptions, Report_140FA92E0* pReport)
{
    const Path_140FA92E0 tPath(pFile);
    if (tPath.IsEmpty())
        return nullptr;
    bool bReload = pFlags->bReload;
    if (!bReload)
    {
        Guard_140FA92E0 tGuard(Section());
        Node_140FA92E0* const pNode = tTable.FindNode(tPath);
        if (pNode)
        {
            if (Value_140FA92E0* const pValue = &pNode->tValue)
            {
                Resource_140FA92E0* const p = pValue->tResource.pShared;
                if (p && !p->IsEmpty())
                {
                    ++pValue->nUsers;
                    return p;
                }
                bReload = true;
            }
        }
    }
    {
        Resource_140FA92E0* const pNew = New_140FA92E0();
        Ref_140FA92E0<Resource_140FA92E0> tNew(pNew);
        if (pNew)
        {
            sub_0000000140FA89C0(pManager->pStream, pFile, pNew, pOptions);
            if (!pNew->IsEmpty() || pFlags->bKeepEmpty)
            {
                Ref_140FA92E0<Resource_140FA92E0> tOld;
                bool bSwapped = false;
                {
                    Guard_140FA92E0 tGuard(Section());
                    if (Value_140FA92E0* const pValue = Enter(tPath, pNew, tNew, bReload))
                    {
                        tOld.Assign(pValue->tResource.pShared);
                        if (!tOld.pShared->IsEmpty() || !tNew.pShared->IsEmpty())
                        {
                            tOld.pShared->tBefore.Call(tOld.pShared);
                            tOld.pShared->Take(tNew.pShared);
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
                return tNew.pShared;
            }
            tNew.Clear();
        }
    }
    if (pReport)
        pReport->Set(nullptr);
    return nullptr;
}

// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

typedef void* (*AllocHook_140F24FB0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F24FB0 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F24FB0(void* p)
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
    __forceinline void Kill() { Destroy(0); Free_140F24FB0(this); }
    __forceinline void Release() { if (Drop()) Kill(); }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
extern const char g_00000001416695D0[];   // 0x00000001416695D0

__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

// Holds a counted object.
template <class T>
struct Ref_140F24FB0
{
    T* pShared;                             // 0x00

    __forceinline Ref_140F24FB0() : pShared(nullptr) {}
    __forceinline Ref_140F24FB0(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_140F24FB0(const Ref_140F24FB0& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_140F24FB0()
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
struct Text_140F24FB0 : Shared_00000001405A5060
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
struct NoText_140F24FB0 {};
struct Name_140F24FB0
{
    __forceinline Name_140F24FB0(NoText_140F24FB0) {}
    __forceinline Name_140F24FB0(const Name_140F24FB0& t) : tText(t.tText) {}
    Ref_140F24FB0<Text_140F24FB0> tText;

    __forceinline const char* Data() const { const Text_140F24FB0* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407762A0(Data(), n, n); }
    __forceinline unsigned int Length() const { const Text_140F24FB0* p = tText.pShared; if (p) return p->Length(); return 0; }
};
// A list of functions to call when the resource changes.
struct CallbackList_140F260C0
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    void Call(void* pArgument);             // 0x0000000140F260C0
    __forceinline CallbackList_140F260C0() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
struct Resource_140F24FB0;
struct Object_0000000140F25D50;             // both names stand for the resource
void sub_0000000140F25D50(Object_0000000140F25D50* pObject);   // 0x0000000140F25D50
struct Object;
void sub_0000000140F25DD0(Object* left, Object* right);   // 0x0000000140F25DD0
// A resource of 0xC0 bytes that is built, emptied and swapped elsewhere; other code is told before and after its contents change.
struct __declspec(novtable) Resource_140F24FB0 : Shared_00000001405A5060
{
    CallbackList_140F260C0 tBefore;         // 0x10
    CallbackList_140F260C0 tAfter;          // 0x28
    char unk0x40[0x30];                     // 0x40
    void* pItems;                           // 0x70
    char unk0x78[0x48];                     // 0x78

    __forceinline bool IsEmpty() const { return !pItems; }

    __forceinline void Take(Resource_140F24FB0* p)
    {
        if (p)
            sub_0000000140F25DD0((Object*)this, (Object*)p);
        else
            sub_0000000140F25D50((Object_0000000140F25D50*)this);
    }
};
Resource_140F24FB0* sub_0000000140F25B60(void* pMemory);   // 0x0000000140F25B60
struct Value_140F24FB0
{
    Ref_140F24FB0<Resource_140F24FB0> tResource;   // 0x00
    unsigned int nUsers;                    // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140F24FB0 : Shared_00000001405A5060
{
    Link_140F24FB0* pPrevious;              // 0x10
    Link_140F24FB0* pNext;                  // 0x18

    __forceinline Link_140F24FB0() : pPrevious(nullptr), pNext(nullptr) {}
};
struct __declspec(novtable) NodeBase_140F24FB0 : Link_140F24FB0
{
    __forceinline NodeBase_140F24FB0() { *(const void**)this = g_00000001416695D0; }
};
struct __declspec(novtable) Node_140F24FB0 : NodeBase_140F24FB0
{
    Name_140F24FB0 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140F24FB0 tValue;                 // 0x30

    __forceinline Node_140F24FB0(const Name_140F24FB0& tKeyIn, unsigned int nHashIn, const Value_140F24FB0& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140F24FB0(unsigned long long nSize, unsigned long long nAlign)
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


struct Table_140EB9A20
{
    unsigned int nBuckets;                  // 0x00
    Ref_140F24FB0<Link_140F24FB0>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    Value_140F24FB0* Insert(const Name_140F24FB0& tKey, const Value_140F24FB0& tValue);   // 0x0000000140EB9A20
    __forceinline Node_140F24FB0* FindNode(const Name_140F24FB0& tKey) const
    {
        const unsigned long long nHash = tKey.Hash();
        Node_140F24FB0* p = (Node_140F24FB0*)pBuckets[nHash & (nBuckets - 1)].pShared;
        while (p && !(p->nHash == (unsigned int)nHash && sub_0000000140774530((const Text_140774530&)p->tKey, (const Text_140774530&)tKey)))
            p = (Node_140F24FB0*)p->pPrevious;
        return p;
    }
};

// A pack: only its path is read here.
struct Pack_140F24FB0
{
    char pad00[0x18];
    Name_140F24FB0 tPath;                    // 0x18
};
// Where a file is: in a pack, or on its own.
struct File_140F24FB0
{
    Pack_140F24FB0* pPack;                  // 0x00
    Name_140F24FB0 tName;                    // 0x08
};
// The whole path of a file.
struct Path_140F24FB0 : Name_140F24FB0
{
    __forceinline Path_140F24FB0(const File_140F24FB0* pFile) : Name_140F24FB0(NoText_140F24FB0())
    {
        if (pFile->pPack)
        {
            tText.pShared = pFile->pPack->tPath.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
            Text_140F24FB0* const pOther = pFile->tName.tText.pShared;
            const char* const sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_0000000140773F70((SharedRef_00000001405A5060*)this, pOther->Data(), pOther->Length());
        }
        else
        {
            Text_140F24FB0* const p = pFile->tName.tText.pShared;
            tText.pShared = p;
            if (p)
                p->AddRef();
        }
    }
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Section_140F24FB0
{
    char aData[0x28];
    __forceinline void Lock() { EnterCriticalSection((CRITICAL_SECTION*)aData); }
    __forceinline void Unlock() { LeaveCriticalSection((CRITICAL_SECTION*)aData); }
};
struct Guard_140F24FB0
{
    Section_140F24FB0& t;
    __forceinline Guard_140F24FB0(CRITICAL_SECTION* p) : t(*(Section_140F24FB0*)p) { t.Lock(); }
    __forceinline ~Guard_140F24FB0() { t.Unlock(); }
};
struct Stream_140F24FB0;
struct Options_140F24FB0;
bool sub_0000000140F24690(Stream_140F24FB0* pStream, const File_140F24FB0* pFile, Resource_140F24FB0* pResource, const Options_140F24FB0* pOptions);   // 0x0000000140F24690
// A value as the table keeps it, without the counting.
struct Entry_140F24FB0 { Resource_140F24FB0* pResource; unsigned int nUsers; };
struct Manager_140F24FB0
{
    Stream_140F24FB0* pStream;                // 0x00
};
struct Flags_140F24FB0
{
    bool bReload;                           // 0x00: load again even if the resource is there
    bool bKeepEmpty;                        // 0x01
};
// What the caller learns about the load.
struct Report_140F24FB0
{
    Resource_140F24FB0* pResource;          // 0x00
    bool bDone;                             // 0x08
    float fProgress;                        // 0x0C

    __forceinline void Set(Resource_140F24FB0* p) { pResource = p; bDone = true; fProgress = 1.0f; }
};
__forceinline Resource_140F24FB0* New_140F24FB0()
{
    void* const pMemory = Allocate_140F24FB0(sizeof(Resource_140F24FB0), 8);
    return pMemory ? sub_0000000140F25B60(pMemory) : nullptr;
}
struct Handler_140F24FB0
{
    const void* pVtbl;                      // 0x00
    char aSection[0x28];                    // 0x08
    Table_140EB9A20 tTable;                 // 0x30

    __forceinline CRITICAL_SECTION* Section() { return (CRITICAL_SECTION*)aSection; }
    // Finds the entry whose contents need replacing. Any other case is settled here: the resource that is there is used, or the new one is entered.
    __forceinline Value_140F24FB0* Enter(const Name_140F24FB0& tPath, Resource_140F24FB0* pNew, Ref_140F24FB0<Resource_140F24FB0>& tNew, bool bReload)
    {
        Node_140F24FB0* const pNode = tTable.FindNode(tPath);
        Value_140F24FB0* pValue;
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
        Entry_140F24FB0 tEntry;
        tEntry.pResource = pNew;
        pNew->AddRef();
        tEntry.nUsers = 1;
        tTable.Insert(tPath, (const Value_140F24FB0&)tEntry);
        pNew->Release();
        return nullptr;
    }
    Resource_140F24FB0* Load(Manager_140F24FB0* pManager, void* pUnused, const File_140F24FB0* pFile, const Flags_140F24FB0* pFlags, const Options_140F24FB0* pOptions, Report_140F24FB0* pReport);
};

// Finds the resource of a file, or loads it. When it was there already, it gets the new contents and keeps its place.
// 0x0000000140F24FB0
Resource_140F24FB0* Handler_140F24FB0::Load(Manager_140F24FB0* pManager, void* pUnused, const File_140F24FB0* pFile, const Flags_140F24FB0* pFlags, const Options_140F24FB0* pOptions, Report_140F24FB0* pReport)
{
    const Path_140F24FB0 tPath(pFile);
    if (tPath.IsEmpty())
        return nullptr;
    bool bReload = pFlags->bReload;
    if (!bReload)
    {
        Guard_140F24FB0 tGuard(Section());
        Node_140F24FB0* const pNode = tTable.FindNode(tPath);
        if (pNode)
        {
            if (Value_140F24FB0* const pValue = &pNode->tValue)
            {
                Resource_140F24FB0* const p = pValue->tResource.pShared;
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
        Resource_140F24FB0* const pNew = New_140F24FB0();
        Ref_140F24FB0<Resource_140F24FB0> tNew(pNew);
        if (pNew)
        {
            sub_0000000140F24690(pManager->pStream, pFile, pNew, pOptions);
            if (!pNew->IsEmpty() || pFlags->bKeepEmpty)
            {
                Ref_140F24FB0<Resource_140F24FB0> tOld;
                bool bSwapped = false;
                {
                    Guard_140F24FB0 tGuard(Section());
                    if (Value_140F24FB0* const pValue = Enter(tPath, pNew, tNew, bReload))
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

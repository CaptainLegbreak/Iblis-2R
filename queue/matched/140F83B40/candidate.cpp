// iblis: std:c++17
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

typedef void* (*AllocHook_140F83B40)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F83B40 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F83B40(void* p)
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
    __forceinline void Kill() { Destroy(0); Free_140F83B40(this); }
    __forceinline void Release() { if (Drop()) Kill(); }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
extern const char g_00000001417566F8[];   // 0x00000001417566F8

__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

// Holds a counted object.
template <class T>
struct Ref_140F83B40
{
    T* pShared;                             // 0x00

    __forceinline Ref_140F83B40() : pShared(nullptr) {}
    __forceinline Ref_140F83B40(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_140F83B40(const Ref_140F83B40& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_140F83B40()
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
struct Text_140F83B40 : Shared_0000000140614050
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
struct NoText_140F83B40 {};
struct Name_140F83B40
{
    __forceinline Name_140F83B40(NoText_140F83B40) {}
    __forceinline Name_140F83B40(const Name_140F83B40& t) : tText(t.tText) {}
    Ref_140F83B40<Text_140F83B40> tText;

    __forceinline const char* Data() const { const Text_140F83B40* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407E73C0(Data(), n, n); }
    __forceinline unsigned int Length() const { const Text_140F83B40* p = tText.pShared; if (p) return p->Length(); return 0; }
};
// A list of functions to call when the resource changes.
struct CallbackList_140F84220
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    void sub_0000000140F84220(void* pArgument);   // 0x0000000140F84220
    __forceinline CallbackList_140F84220() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
template <class T> __forceinline void Swap_140F83B40(T& a, T& b) { const T t = a; a = b; b = t; }
template <class T>
struct Array_140F83B40
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    __forceinline Array_140F83B40() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline void Swap(Array_140F83B40& t) { Swap_140F83B40(pData, t.pData); Swap_140F83B40(nSize, t.nSize); Swap_140F83B40(nCapacity, t.nCapacity); }
};
extern const char g_00000001417B3520[];   // 0x00000001417B3520
extern const char g_00000001417B3498[];   // 0x00000001417B3498
struct __declspec(novtable) ResourceTop_140F83B40 : Shared_0000000140614050
{
    __forceinline ResourceTop_140F83B40() { *(const void**)this = g_00000001417B3520; }
};
struct __declspec(novtable) ResourceLists_140F83B40 : ResourceTop_140F83B40
{
    CallbackList_140F84220 tBefore;         // 0x10
    CallbackList_140F84220 tAfter;          // 0x28
};
struct __declspec(novtable) ResourceBase_140F83B40 : ResourceLists_140F83B40
{
    __forceinline ResourceBase_140F83B40() { *(const void**)this = g_00000001417B3498; }
};
// A resource with two arrays and a number; other code is told before and after its contents change.
struct Resource_140F83B40;
void sub_0000000140F84110(Resource_140F83B40* pThis);   // 0x0000000140F84110
struct __declspec(novtable) Resource_140F83B40 : ResourceBase_140F83B40
{
    Array_140F83B40<char> t40;               // 0x40
    Array_140F83B40<char> t50;               // 0x50
    float f60;                              // 0x60
    __forceinline Resource_140F83B40() : f60(0.0f) {}
    __forceinline void Take(Resource_140F83B40* p)
    {
        if (p)
            Swap(*p);
        else
            sub_0000000140F84110(this);
    }
    __forceinline void Swap(Resource_140F83B40& t) { t40.Swap(t.t40); t50.Swap(t.t50); Swap_140F83B40(f60, t.f60); }
};
struct Value_140F83B40
{
    Ref_140F83B40<Resource_140F83B40> tResource;   // 0x00
    unsigned int nUsers;                    // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140F83B40 : Shared_0000000140614050
{
    Link_140F83B40* pPrevious;              // 0x10
    Link_140F83B40* pNext;                  // 0x18

    __forceinline Link_140F83B40() : pPrevious(nullptr), pNext(nullptr) {}
};
struct __declspec(novtable) NodeBase_140F83B40 : Link_140F83B40
{
    __forceinline NodeBase_140F83B40() { *(const void**)this = g_00000001417566F8; }
};
struct __declspec(novtable) Node_140F83B40 : NodeBase_140F83B40
{
    Name_140F83B40 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140F83B40 tValue;                 // 0x30

    __forceinline Node_140F83B40(const Name_140F83B40& tKeyIn, unsigned int nHashIn, const Value_140F83B40& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140F83B40(unsigned long long nSize, unsigned long long nAlign)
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

struct Table_140F83B40
{
    unsigned int nBuckets;                  // 0x00
    Ref_140F83B40<Link_140F83B40>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __forceinline Node_140F83B40* FindNode(const Name_140F83B40& tKey) const
    {
        const unsigned long long nHash = tKey.Hash();
        Node_140F83B40* p = (Node_140F83B40*)pBuckets[nHash & (nBuckets - 1)].pShared;
        while (p && !(p->nHash == (unsigned int)nHash && sub_00000001407E5650((const Text_1407E5650&)p->tKey, (const Text_1407E5650&)tKey)))
            p = (Node_140F83B40*)p->pPrevious;
        return p;
    }
};

// A pack: only its path is read here.
struct Pack_140F83B40
{
    char pad00[0x18];
    Name_140F83B40 tPath;                    // 0x18
};
// Where a file is: in a pack, or on its own.
struct File_140F83B40
{
    Pack_140F83B40* pPack;                  // 0x00
    Name_140F83B40 tName;                    // 0x08
};
// The whole path of a file.
struct Path_140F83B40 : Name_140F83B40
{
    __forceinline Path_140F83B40(const File_140F83B40* pFile) : Name_140F83B40(NoText_140F83B40())
    {
        if (pFile->pPack)
        {
            tText.pShared = pFile->pPack->tPath.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
            Text_140F83B40* const pOther = pFile->tName.tText.pShared;
            const char* const sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_00000001407E5090((SharedRef_0000000140614050*)this, pOther->Data(), pOther->Length());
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
struct Section_140F83B40
{
    char aData[0x28];
    __forceinline void Lock() { EnterCriticalSection((CRITICAL_SECTION*)aData); }
    __forceinline void Unlock() { LeaveCriticalSection((CRITICAL_SECTION*)aData); }
};
struct Guard_140F83B40
{
    Section_140F83B40& t;
    __forceinline Guard_140F83B40(CRITICAL_SECTION* p) : t(*(Section_140F83B40*)p) { t.Lock(); }
    __forceinline ~Guard_140F83B40() { t.Unlock(); }
};
struct Stream_140F83B40;
struct Options_140F83B40
{
    bool b0, b1, b2, b3;                    // all set at once: only the third is true
};
bool sub_0000000140F828C0(Stream_140F83B40* pStream, const File_140F83B40* pFile, Resource_140F83B40* pResource, const Options_140F83B40* pOptions);   // 0x0000000140F828C0
struct Manager_140F83B40
{
    Stream_140F83B40* pStream;              // 0x00
};
__forceinline Resource_140F83B40* New_140F83B40()
{
    void* const pMemory = Allocate_140F83B40(sizeof(Resource_140F83B40), 8);
    return pMemory ? new (pMemory) Resource_140F83B40() : nullptr;
}
struct Handler_140F83B40
{
    const void* pVtbl;                      // 0x00
    char aSection[0x28];                    // 0x08
    Table_140F83B40 tTable;                 // 0x30

    __forceinline CRITICAL_SECTION* Section() { return (CRITICAL_SECTION*)aSection; }
    __forceinline const Value_140F83B40* FindLocked(const Name_140F83B40& tName)
    {
        const Guard_140F83B40 tGuard(Section());
        Node_140F83B40* const p = tTable.FindNode(tName);
        if (!p)
            return nullptr;
        return &p->tValue;
    }

    void Reload(Manager_140F83B40* pManager, const File_140F83B40* pFile);
};

// Loads a file again and gives the resource that is in use its new contents.
// 0x0000000140F83B40
void Handler_140F83B40::Reload(Manager_140F83B40* pManager, const File_140F83B40* pFile)
{
    if (pFile->tName.IsEmpty())
        return;
    const Path_140F83B40 tPath(pFile);
    if (!FindLocked(tPath))
        return;
    Options_140F83B40 tOptions;
    *(int*)&tOptions = 0x10000;
    Resource_140F83B40* const pNew = New_140F83B40();
    Ref_140F83B40<Resource_140F83B40> tNew(pNew);
    if (pNew && !sub_0000000140F828C0(pManager->pStream, pFile, pNew, &tOptions))
        tNew.Clear();
    Guard_140F83B40 tGuard(Section());
    Node_140F83B40* pNode = tTable.FindNode(tPath);
    if (pNode)
    {
        if (Value_140F83B40* const pValue = &pNode->tValue)
        {
            Ref_140F83B40<Resource_140F83B40> tOld = pValue->tResource;
            tOld.pShared->tBefore.sub_0000000140F84220(tOld.pShared);
            tOld.pShared->Take(tNew.pShared);
            tOld.pShared->tAfter.sub_0000000140F84220(tOld.pShared);
        }
    }
}

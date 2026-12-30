// iblis: std:c++17
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
// 0x1405AD780's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1405AD780 {
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10


struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};

// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x00000001405AD780
static __declspec(noinline) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared)
{
    Shared_00000001405A5060* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
    }
}
}

// 0x140EB77A0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140EB77A0 {
// Swaps the contents of two objects field by field (everything after the first 16 bytes).
template <typename T>
static __forceinline void Swap_0000000140EB77A0(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

struct Object_0000000140EB77A0
{
    void* p00;              // 0x00
    void* p08;              // 0x08
    void* p10;              // 0x10
    int n18;                // 0x18
    int n1C;                // 0x1C
    void* p20;              // 0x20
    int n28;                // 0x28
    int n2C;                // 0x2C
    int n30;                // 0x30
    void* p38;              // 0x38
    int n40;                // 0x40
    int n44;                // 0x44
    void* p48;              // 0x48
    int n50;                // 0x50
    int n54;                // 0x54
};

// 0x0000000140EB77A0
static __declspec(noinline) void sub_0000000140EB77A0(Object_0000000140EB77A0* pThis, Object_0000000140EB77A0* pOther)
{
    Swap_0000000140EB77A0(pThis->p10, pOther->p10);
    Swap_0000000140EB77A0(pThis->n18, pOther->n18);
    Swap_0000000140EB77A0(pThis->n1C, pOther->n1C);
    Swap_0000000140EB77A0(pThis->p20, pOther->p20);
    Swap_0000000140EB77A0(pThis->n28, pOther->n28);
    Swap_0000000140EB77A0(pThis->n2C, pOther->n2C);
    Swap_0000000140EB77A0(pThis->n30, pOther->n30);
    Swap_0000000140EB77A0(pThis->p38, pOther->p38);
    Swap_0000000140EB77A0(pThis->n40, pOther->n40);
    Swap_0000000140EB77A0(pThis->n44, pOther->n44);
    Swap_0000000140EB77A0(pThis->p48, pOther->p48);
    Swap_0000000140EB77A0(pThis->n50, pOther->n50);
    Swap_0000000140EB77A0(pThis->n54, pOther->n54);
}
}
#include <atomic>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

typedef void* (*AllocHook_140EB8F60)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140EB8F60 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

__forceinline void Free_140EB8F60(void* p)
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
    __forceinline void Kill() { Destroy(0); Free_140EB8F60(this); }
    __forceinline void Release() { if (Drop()) Kill(); }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__forceinline void call_1405AD780(SharedRef_00000001405A5060* a0, Shared_00000001405A5060* a1) { callee_1405AD780::sub_00000001405AD780((callee_1405AD780::SharedRef_00000001405A5060*)a0, (callee_1405AD780::Shared_00000001405A5060*)a1); }
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
extern const char g_00000001416695D0[];   // 0x00000001416695D0

__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

struct NoText_140EB8F60 {};
// Holds a counted object.
template <class T>
struct Ref_140EB8F60
{
    T* pShared;                             // 0x00

    __forceinline Ref_140EB8F60(NoText_140EB8F60) {}          // left for a callee to fill in
    __forceinline Ref_140EB8F60(T* p) : pShared(p)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_140EB8F60(const Ref_140EB8F60& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~Ref_140EB8F60()
    {
        T* const p = pShared;
        if (p && p->Drop())
            pShared->Kill();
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
struct Text_140EB8F60 : Shared_00000001405A5060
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
struct Name_140EB8F60
{
    __forceinline Name_140EB8F60(NoText_140EB8F60 t) : tText(t) {}
    __forceinline Name_140EB8F60(const Name_140EB8F60& t) : tText(t.tText) {}
    Ref_140EB8F60<Text_140EB8F60> tText;

    __forceinline const char* Data() const { const Text_140EB8F60* p = tText.pShared; if (p) return p->Data(); return nullptr; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407762A0(Data(), n, n); }
    __forceinline unsigned int Length() const { const Text_140EB8F60* p = tText.pShared; if (p) return p->Length(); return 0; }
};
// A list of functions to call when the resource changes.
struct CallbackList_140EB9360
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    unsigned int volatile nVersion;         // 0x14

    void Call(void* pArgument);   // 0x0000000140EB9360
    __forceinline CallbackList_140EB9360() : pElements(nullptr), nCount(0), nCapacity(0), nLock(0), nVersion(0) {}
};
template <class T>
struct Array_140EB8F60
{
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Array_140EB8F60() : pData(nullptr), nSize(0), nCapacity(0) {}
};
extern const char g_00000001416C27C8[];   // 0x00000001416C27C8
// A resource; other code is told before and after its contents change.
struct __declspec(novtable) ResourceBase_140EB8F60 : Shared_00000001405A5060
{
    __forceinline ResourceBase_140EB8F60() { *(const void**)this = g_00000001416C27C8; }
};
struct __declspec(novtable) Resource_140EB8F60 : ResourceBase_140EB8F60
{
    Array_140EB8F60<void> t10;              // 0x10
    Array_140EB8F60<void> t20;              // 0x20
    int n30;                                // 0x30
    Array_140EB8F60<void> t38;              // 0x38
    Array_140EB8F60<void> t48;              // 0x48
    CallbackList_140EB9360 tBefore;         // 0x58
    CallbackList_140EB9360 tAfter;          // 0x70

    __forceinline Resource_140EB8F60() : n30(0) {}
    __forceinline void Clear() { t10.nSize = 0; t20.nSize = 0; n30 = 0; t38.nSize = 0; t48.nSize = 0; }
};
__forceinline void call_140EB77A0(Resource_140EB8F60* a0, Resource_140EB8F60* a1) { callee_140EB77A0::sub_0000000140EB77A0((callee_140EB77A0::Object_0000000140EB77A0*)a0, (callee_140EB77A0::Object_0000000140EB77A0*)a1); }
struct Value_140EB8F60
{
    Ref_140EB8F60<Resource_140EB8F60> tResource;   // 0x00
    unsigned int nUsers;                    // 0x08
};

// A link of a list whose neighbours keep each other alive.
struct __declspec(novtable) Link_140EB8F60 : Shared_00000001405A5060
{
    Link_140EB8F60* pPrevious;              // 0x10
    Link_140EB8F60* pNext;                  // 0x18

    __forceinline Link_140EB8F60() : pPrevious(nullptr), pNext(nullptr) {}
};
struct __declspec(novtable) NodeBase_140EB8F60 : Link_140EB8F60
{
    __forceinline NodeBase_140EB8F60() { *(const void**)this = g_00000001416695D0; }
};
struct __declspec(novtable) Node_140EB8F60 : NodeBase_140EB8F60
{
    Name_140EB8F60 tKey;                    // 0x20
    unsigned int nHash;                     // 0x28
    Value_140EB8F60 tValue;                 // 0x30

    __forceinline Node_140EB8F60(const Name_140EB8F60& tKeyIn, unsigned int nHashIn, const Value_140EB8F60& tValueIn) : tKey(tKeyIn), nHash(nHashIn), tValue(tValueIn) {}
};

__forceinline void* Allocate_140EB8F60(unsigned long long nSize, unsigned long long nAlign)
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

struct Table_140EB8F60
{
    unsigned int nBuckets;                  // 0x00
    Ref_140EB8F60<Link_140EB8F60>* pBuckets;   // 0x08
    unsigned int nFirst;                    // 0x10: no bucket before this one is in use
    unsigned int nCount;                    // 0x14

    __forceinline Node_140EB8F60* FindNode(const Name_140EB8F60& tKey) const
    {
        const unsigned long long nHash = tKey.Hash();
        Node_140EB8F60* p = (Node_140EB8F60*)pBuckets[nHash & (nBuckets - 1)].pShared;
        while (p && !(p->nHash == (unsigned int)nHash && sub_0000000140774530((const Text_140774530&)p->tKey, (const Text_140774530&)tKey)))
            p = (Node_140EB8F60*)p->pPrevious;
        return p;
    }
};

// A pack: only its path is read here.
struct Pack_140EB8F60
{
    char pad00[0x18];
    Name_140EB8F60 tPath;                    // 0x18
};
// Where a file is: in a pack, or on its own.
struct File_140EB8F60
{
    Pack_140EB8F60* pPack;                  // 0x00
    Name_140EB8F60 tName;                    // 0x08
};
// The whole path of a file.
struct Path_140EB8F60 : Name_140EB8F60
{
    __forceinline Path_140EB8F60(const File_140EB8F60* pFile) : Name_140EB8F60(NoText_140EB8F60())
    {
        if (pFile->pPack)
        {
            tText.pShared = pFile->pPack->tPath.tText.pShared;
            if (tText.pShared)
                tText.pShared->AddRef();
            Text_140EB8F60* const pOther = pFile->tName.tText.pShared;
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
struct Section_140EB8F60
{
    char aData[0x28];
    __forceinline void Lock() { EnterCriticalSection((CRITICAL_SECTION*)aData); }
    __forceinline void Unlock() { LeaveCriticalSection((CRITICAL_SECTION*)aData); }
};
struct Guard_140EB8F60
{
    Section_140EB8F60& t;
    __forceinline Guard_140EB8F60(CRITICAL_SECTION* p) : t(*(Section_140EB8F60*)p) { t.Lock(); }
    __forceinline ~Guard_140EB8F60() { t.Unlock(); }
};
struct Stream_140EB8F60;
struct Options_140EB8F60
{
    bool b0, b1, b2, b3;                    // all set at once: only the third is true
};
bool sub_0000000140EB80D0(Stream_140EB8F60* pStream, const File_140EB8F60* pFile, Resource_140EB8F60* pResource, const Options_140EB8F60* pOptions);   // 0x0000000140EB80D0
struct Manager_140EB8F60
{
    Stream_140EB8F60* pStream;               // 0x00
};
__forceinline Ref_140EB8F60<Resource_140EB8F60> Load_140EB8F60(const Manager_140EB8F60* pManager, const File_140EB8F60* pFile, const Options_140EB8F60* pOptions)
{
    void* const pMemory = Allocate_140EB8F60(sizeof(Resource_140EB8F60), 8);
    Resource_140EB8F60* const p = pMemory ? new (pMemory) Resource_140EB8F60 : nullptr;
    Ref_140EB8F60<Resource_140EB8F60> tResult(p);
    if (p && !sub_0000000140EB80D0(pManager->pStream, pFile, p, pOptions))
        call_1405AD780((SharedRef_00000001405A5060*)&tResult, nullptr);
    return tResult;
}
struct Handler_140EB8F60
{
    const void* pVtbl;                      // 0x00
    char aSection[0x28];                    // 0x08
    Table_140EB8F60 tTable;                 // 0x30

    __forceinline CRITICAL_SECTION* Section() { return (CRITICAL_SECTION*)aSection; }
    __forceinline const Value_140EB8F60* FindLocked(const Name_140EB8F60& tName)
    {
        const Guard_140EB8F60 tGuard(Section());
        Node_140EB8F60* const p = tTable.FindNode(tName);
        if (!p)
            return nullptr;
        return &p->tValue;
    }

    void Reload(Manager_140EB8F60* pManager, const File_140EB8F60* pFile);
};

// Loads a file again and gives the resource that is in use its new contents.
// 0x0000000140EB8F60
void Handler_140EB8F60::Reload(Manager_140EB8F60* pManager, const File_140EB8F60* pFile)
{
    if (pFile->tName.IsEmpty())
        return;
    const Path_140EB8F60 tPath(pFile);
    if (!FindLocked(tPath))
        return;
    Options_140EB8F60 tOptions;
    *(int*)&tOptions = 0x10000;
    Ref_140EB8F60<Resource_140EB8F60> tNew = Load_140EB8F60(pManager, pFile, &tOptions);
    Guard_140EB8F60 tGuard(Section());
    Node_140EB8F60* pNode = tTable.FindNode(tPath);
    if (pNode)
    {
        if (Value_140EB8F60* const pValue = &pNode->tValue)
        {
            Ref_140EB8F60<Resource_140EB8F60> tOld = pValue->tResource;
            tOld.pShared->tBefore.Call(tOld.pShared);
            if (tNew.pShared)
                call_140EB77A0(tOld.pShared, tNew.pShared);
            else
                tOld.pShared->Clear();
            tOld.pShared->tAfter.Call(tOld.pShared);
        }
    }
}

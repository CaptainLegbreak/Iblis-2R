#include <atomic>
#include <new>
#include <intrin.h>

using Size=unsigned long long;
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
struct _RTL_SRWLOCK;
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141D3AEC8;   // 0x0000000141D3AEC8
struct sub_0000000140B4D810_Object { void* pUnknown; };
extern sub_0000000140B4D810_Object g_0000000141D3AE30;   // 0x0000000141D3AE30
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPoolArg);   // 0x0000000140B4DC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    __forceinline String_1400357E0() { nSize = 0; pData = reinterpret_cast<char*>(this + 1); nCapacity = 0x800000000000000Full; *pData = 0; }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
template <unsigned long long N>
struct FixedString_14075ABC0 : String_1400357E0
{
    char aBuffer[N];                        // 0x18
    __forceinline FixedString_14075ABC0() { nCapacity = (N - 1) | 0x8000000000000000ull; }
    __forceinline void Set(const char* sz) { assign(sz, *sz ? strlen(sz) : 0); }
};
struct Ref_7CA1F0
{
    void* pTable;
    std::atomic<long> uses, weaks;
};
__forceinline bool AddRefIfUsed(Ref_7CA1F0* pRef)
{
    long nCount = pRef->uses.load(std::memory_order_relaxed);
    while (nCount != 0)
    {
        const long nOld = _InterlockedCompareExchange(reinterpret_cast<long volatile*>(&pRef->uses), nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}
struct Array_1402811F0;
void sub_00000001402811F0(Array_1402811F0* pArray, void* const& pValue);   // 0x00000001402811F0
struct Vector_14075ABC0 { void* pData; Size nSize; Size nCapacity; __forceinline Vector_14075ABC0() : pData(nullptr), nSize(0), nCapacity(0) {} };
struct Pair_14075ABC0 { unsigned int nFolder; unsigned int nUnknown; __forceinline Pair_14075ABC0() : nFolder(0), nUnknown(0) {} };
struct Weak_7CA1F0 { void* object; Ref_7CA1F0* rep; __forceinline Weak_7CA1F0() : object(nullptr), rep(nullptr) {} };
struct Owner_7CA1F0
{
    FixedString_14075ABC0<0x20> tName;      // 0x000
    FixedString_14075ABC0<0x30C> tPath;     // 0x038
    Vector_14075ABC0 tContents;             // 0x360
    Pair_14075ABC0 tFolder;                 // 0x378
    std::atomic<int> nState;                // 0x380
    char unk0x384[0x390 - 0x384];
    bool b390;                              // 0x390
    bool b391;                              // 0x391
    Weak_7CA1F0 weak;                       // 0x398
    __forceinline Owner_7CA1F0() : tContents(), tFolder(), nState(1), weak() { b390 = false; b391 = false; nState = 0; }
};
struct Shared_7CA1F0
{
    void* object;                           // 0x00
    Ref_7CA1F0* rep;                        // 0x08
    Owner_7CA1F0* owner;                    // 0x10
    Shared_7CA1F0(Owner_7CA1F0*);   // 0x0000000140759450
    __forceinline Shared_7CA1F0(const Shared_7CA1F0& t) : object(t.object), rep(t.rep) { Take(); owner = t.owner; }
    __forceinline void Take()
    {
        if (Ref_7CA1F0* const pRef = rep)
        {
            if (!AddRefIfUsed(pRef))
                object = nullptr;
        }
    }
};
struct OptionalShared_140085030;
void sub_0000000140085030(OptionalShared_140085030* pOptional);   // 0x0000000140085030
struct OptionalFile_14075A9E0
{
    __declspec(align(8)) char aFile[sizeof(Shared_7CA1F0)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline Shared_7CA1F0& operator*() { return *reinterpret_cast<Shared_7CA1F0*>(aFile); }
    __forceinline ~OptionalFile_14075A9E0() { sub_0000000140085030(reinterpret_cast<OptionalShared_140085030*>(this)); }
};
struct Folder_14075A9E0
{
    Array_1402811F0* apOwners[3];           // 0x000
    char unk0x018[0x120 - 0x18];
};
struct Store_14075A9E0
{
    char pad000[0xA0];
    Folder_14075A9E0 aFolders[4];           // 0xA0
    OptionalFile_14075A9E0 sub_000000014075A9E0(unsigned int nFolder, const char* szName);   // 0x000000014075A9E0
    Shared_7CA1F0 sub_000000014075ABC0(unsigned int nFolder, const char* szName);
};
struct Lock_14075ABC0
{
    _RTL_SRWLOCK* pLock;
    __forceinline Lock_14075ABC0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Lock_14075ABC0() { ReleaseSRWLockExclusive(pLock); }
};
__forceinline void* AllocateOwner()
{
    Lock_14075ABC0 tLock(&g_0000000141D3AEC8);
    return sub_0000000140B4DC60(&g_0000000141D3AE30);
}
__forceinline Owner_7CA1F0* CreateOwner(unsigned int nFolder, const char* szName)
{
    Owner_7CA1F0* pNew = new (AllocateOwner()) Owner_7CA1F0;
    pNew->tName.Set(szName);
    pNew->tFolder.nFolder = nFolder;
    return pNew;
}

// 0x000000014075ABC0
Shared_7CA1F0 Store_14075A9E0::sub_000000014075ABC0(unsigned int nFolder, const char* szName)
{
    Folder_14075A9E0& tFolder = aFolders[nFolder];
    {
        OptionalFile_14075A9E0 tFound = sub_000000014075A9E0(nFolder, szName);
        if (tFound.bHasValue)
            return *tFound;
    }
    Owner_7CA1F0* pOwner = CreateOwner(nFolder, szName);
    sub_00000001402811F0(reinterpret_cast<Array_1402811F0*>(&tFolder), reinterpret_cast<void* const&>(pOwner));
    return Shared_7CA1F0(pOwner);
}

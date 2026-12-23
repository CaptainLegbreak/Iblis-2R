// iblis: std:c++17
#include <new>
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pnValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1404C6580
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline void Decwref()
    {
        long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nOld - 1 == 0)
            DeleteThis();
    }
    __forceinline void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
};

struct D2CriticalSectionStrc;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pSection);

struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;
};
struct Target_140090FE0;

// A folder of the store: the section that guards it, shared, and its files.
struct File_1404C6580 : D2LockStrc
{
    RefCount_1404C6580* pRep;               // 0x08
    Target_140090FE0* pContents;            // 0x10

    __forceinline ~File_1404C6580()
    {
        if (pRep)
            pRep->Decref();
    }
};
struct Store_1404C6580
{
    File_1404C6580 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
void sub_00000001407CAA20(Store_1404C6580* pStore, bool bWait);   // 0x00000001407CAA20
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140090FE0 does
struct Buffer_1407CD630
{
    char unk0x00[0x58];
    int nKind;                              // 0x58
    long long nTime;                        // 0x60
};
Buffer_1407CD630* sub_00000001407C9A20(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9A20
Buffer_1407CD630* sub_00000001407C9B70(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9B70
// iblis: differs the same object under the type this unit uses
int sub_00000001404CA410(char* szBuffer, const char* szFormat, ...);   // 0x00000001404CA410

// A string whose first characters are kept in place; the top bit of its capacity marks storage it does not own.
struct StringBase
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    StringBase() {}
};
template <unsigned int N>
struct FixedString : StringBase
{
    char aMore[N - 0x10];                   // 0x28

    __forceinline FixedString()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
        nCapacity = N - 1;
        bNotOwned = 1;
    }
};

struct Entry_1404CA600
{
    unsigned long long nId;                 // 0x000
    FixedString<0x100> tName;               // 0x008
    FixedString<0x400> tPath;               // 0x120
    long long nTime;                        // 0x538
};
struct Less_1404CA600
{
    bool operator()(const Entry_1404CA600& a, const Entry_1404CA600& b) const { return a.nId < b.nId; }
};
void sub_00000001404CABB0(Entry_1404CA600* first, Entry_1404CA600* last, Entry_1404CA600* pBuffer, Less_1404CA600 compare);   // 0x00000001404CABB0
void sub_00000001404CA580(Entry_1404CA600* pFirst, Entry_1404CA600* pLast);   // 0x00000001404CA580
// iblis: differs the same object under the type this unit uses

struct Array_1415B3BF0
{
    Entry_1404CA600* pData;                 // 0x00
    unsigned long long nCount;              // 0x08

    __forceinline Entry_1404CA600* begin() { return pData; }
    __forceinline Entry_1404CA600* end() { return pData + nCount; }
};
extern Array_1415B3BF0 g_00000001419F9630;   // 0x00000001419F9630
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
union D2LargeIntegerStrc
{
    struct
    {
        unsigned int dwLowPart;
        unsigned int dwHighPart;
    };
    long long nQuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40

// non-original: the loop runs once; it keeps the product from being spread over the difference, as the original's
// late inlining did.
inline long long GetSystemTimeNanoseconds()
{
    D2FileTimeStrc tTime;
    g_0000000141D1CA40(&tTime);
    D2LargeIntegerStrc tValue;
    tValue.dwHighPart = tTime.dwHighDateTime;
    tValue.dwLowPart = tTime.dwLowDateTime;
    long long nTime = 0;
    const long long nTicks = tValue.nQuadPart - 116444736000000000ll;
    for (int i = 0; i < 1; ++i)
        nTime += nTicks * 100;
    return nTime;
}

inline void SortEntries(Entry_1404CA600* first, Entry_1404CA600* last)
{
    const long long nCount = last - first;
    if (nCount > 1)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long)>(pAllocator))[1];
        Entry_1404CA600* const pBuffer = static_cast<Entry_1404CA600*>(pfnAlloc(pAllocator, nCount * sizeof(Entry_1404CA600), 16));
        Entry_1404CA600* const pBufferEnd = pBuffer + nCount;
        for (Entry_1404CA600* pEntry = pBuffer; pEntry != pBufferEnd; ++pEntry)
            new (pEntry) Entry_1404CA600();
        sub_00000001404CABB0(first, last, pBuffer, {});
        sub_00000001404CA580(pBuffer, pBufferEnd);
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
}

// Reads when each character's controller layout was last used, noting it now for those that have none, and sorts them.
// 0x00000001404C6580
void sub_00000001404C6580()
{
    Store_1404C6580* const pStore = static_cast<Store_1404C6580*>(((void*)sub_00000001407CA910()));
    sub_00000001407CAA20(pStore, true);
    char szFile[66] = {};
    File_1404C6580 tFile = static_cast<Store_1404C6580*>(((void*)sub_00000001407CA910()))->sub_00000001407CB8B0(g_PlayerIndex, "Settings");
    for (Entry_1404CA600& tEntry : g_00000001419F9630)
    {
        tEntry.nTime = GetSystemTimeNanoseconds();
        sub_00000001404CA410(szFile, "%s.ctlo", tEntry.tName.pData);
        sub_0000000140090F10(&tFile, tFile);
        Target_140090FE0* const pContents = tFile.pContents;
        Buffer_1407CD630* pBuffer = sub_00000001407C9B70(pContents, szFile, true);
        if (!pBuffer)
        {
            sub_00000001404CA410(szFile, "%s%llu.ctlo", tEntry.tName.pData, tEntry.nId);
            pBuffer = sub_00000001407C9B70(pContents, szFile, true);
        }
        if (!pBuffer)
        {
            pBuffer = sub_00000001407C9A20(pContents, szFile, false);
            pBuffer->nTime = tEntry.nTime;
            pBuffer->nKind = 4;
        }
        else
            tEntry.nTime = pBuffer->nTime;
        LeaveCriticalSection(tFile.pSection);
    }
    SortEntries(g_00000001419F9630.begin(), g_00000001419F9630.end());
}

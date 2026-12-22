#include <atomic>
// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140159B30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;                    // 0x08
    std::atomic<long> nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(reinterpret_cast<long volatile*>(&nUses), nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            long nLeft = nWeaks.fetch_sub(1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
struct Target_140090FE0;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_140159B30 : D2LockStrc
{
    RefCount_140159B30* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    File_140159B30(File_140159B30&& tOther)
    {
        pSection = tOther.pSection;
        pRefCount = tOther.pRefCount;
        tOther.pSection = nullptr;
        tOther.pRefCount = nullptr;
        pContents = tOther.pContents;
    }
    ~File_140159B30()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140159B30
{
    File_140159B30 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
void* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140090FE0 does
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Handle_140090FE0
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_140159B30* pRep;                      // 0x08
    Target_140090FE0* pTarget;              // 0x10
    Handle_140090FE0(const File_140159B30& tFile)
    {
        pLock = tFile.pSection;
        pRep = tFile.pRefCount;
        if (pRep && !pRep->AddRefIfUsed())
            pLock = nullptr;
        pTarget = tFile.pContents;
    }
    Handle_140090FE0(const Handle_140090FE0& tOther);
};
void sub_00000001407C9F90(Target_140090FE0* pTarget, Handle_140090FE0 tHandle);   // 0x00000001407C9F90
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140159B30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_140159B30(const String_140159B30& tOther);
    __forceinline ~String_140159B30()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct SaveFile_140159B30
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    char aUnk18[0x40];                      // 0x18
    int nState;                             // 0x58
    __forceinline void Cancel()
    {
        AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
        nState = 5;
        p10 = nullptr;
        ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
    }
};
struct Entry_14015A330;
struct Json_14015A330;
Entry_14015A330* sub_00000001407C9B70(Json_14015A330* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9B70
struct Queue_140159190;
struct Entries_140159190;
struct Buffer_1407CD630;
Buffer_1407CD630* sub_00000001407C9A20(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9A20
void sub_0000000140159190(Queue_140159190* pQueue, const Entries_140159190* pEntries);   // 0x0000000140159190
String_140159B30 sub_00000001404C61E0();   // 0x00000001404C61E0
// iblis: differs the string comes back by value, which passes the same hidden pointer as the verified view's argument
int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern char g_00000001419E95F0[];   // 0x00000001419E95F0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct sub_000000014002CEB0_Element { char szName[0x3F]; };
extern sub_000000014002CEB0_Element g_0000000141E11470[8];   // 0x0000000141E11470
extern int g_0000000141D68240;   // 0x0000000141D68240

// A key file's name: the player's, the character's number when there is one, and the ending.
static __forceinline void FormatName(char* szPath, unsigned long long nSize, const char* szPlayer, const char* szId, const char* szEnding)
{
    if (szId)
        sub_00000001400E7CB0(szPath, reinterpret_cast<void*>(nSize), "%s%s%s", szPlayer, szId, szEnding);
    else
        sub_00000001400E7CB0(szPath, reinterpret_cast<void*>(nSize), "%s%s", szPlayer, szEnding);
}

// Writes the default keys to the player's key file and has the folder written. Off the settings folder the file is
// named after the character, and the older one without its number is dropped.
// 0x0000000140159B30
void sub_0000000140159B30()
{
    const unsigned long long nPlayer = static_cast<unsigned int>(g_PlayerIndex);
    const bool bOwnFolder = g_0000000141D68240 == 0;
    const char* const szPlayer = g_0000000141E11470[nPlayer].szName;
    File_140159B30 tFile = static_cast<File_140159B30&&>(bOwnFolder ? static_cast<Store_140159B30*>(sub_00000001407CA910())->sub_00000001407CB8B0(nPlayer, szPlayer) : static_cast<Store_140159B30*>(sub_00000001407CA910())->sub_00000001407CB8B0(nPlayer, "Settings"));
    const char* const szEnding = bOwnFolder ? ".key" : ".keyo";
    char szPath[0x30C];
    FormatName(szPath, sizeof(szPath), szPlayer, !bOwnFolder ? sub_00000001404C61E0().pData : g_00000001415F6C40, szEnding);
    sub_0000000140090F10(&tFile, tFile);
    Target_140090FE0* const pContents = tFile.pContents;
    sub_0000000140159190(reinterpret_cast<Queue_140159190*>(sub_00000001407C9A20(pContents, szPath, false)), reinterpret_cast<const Entries_140159190*>(g_00000001419E95F0));
    sub_00000001407C9F90(pContents, Handle_140090FE0(tFile));
    if (!bOwnFolder)
    {
        FormatName(szPath, sizeof(szPath), szPlayer, nullptr, szEnding);
        SaveFile_140159B30* pOld = reinterpret_cast<SaveFile_140159B30*>(sub_00000001407C9B70(reinterpret_cast<Json_14015A330*>(pContents), szPath, true));
        if (pOld)
            pOld->Cancel();
    }
    LeaveCriticalSection(tFile.pSection);
}

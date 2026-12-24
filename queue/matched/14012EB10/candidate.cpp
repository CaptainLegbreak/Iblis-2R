#include <atomic>
// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14012EB10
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
struct Target_140080350;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14012EB10 : D2LockStrc
{
    RefCount_14012EB10* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    File_14012EB10(File_14012EB10&& tOther)
    {
        pSection = tOther.pSection;
        pRefCount = tOther.pRefCount;
        tOther.pSection = nullptr;
        tOther.pRefCount = nullptr;
        pContents = tOther.pContents;
    }
    ~File_14012EB10()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_14012EB10
{
    File_14012EB10 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140080350 does
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Handle_140080350
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_14012EB10* pRep;                      // 0x08
    Target_140080350* pTarget;              // 0x10
    Handle_140080350(const File_14012EB10& tFile)
    {
        pLock = tFile.pSection;
        pRep = tFile.pRefCount;
        if (pRep && !pRep->AddRefIfUsed())
            pLock = nullptr;
        pTarget = tFile.pContents;
    }
    Handle_140080350(const Handle_140080350& tOther);
};
void sub_00000001407591F0(Target_140080350* pTarget, Handle_140080350 tHandle);   // 0x00000001407591F0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14012EB10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_14012EB10(const String_14012EB10& tOther);
    __forceinline ~String_14012EB10()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct SaveFile_14012EB10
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
struct Entry_14012F310;
struct Json_14012F310;
Entry_14012F310* sub_0000000140758E30(Json_14012F310* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30
struct Queue_14012E170;
struct Entries_14012E170;
struct Buffer_14075C6F0;
Buffer_14075C6F0* sub_0000000140758CE0(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758CE0
void sub_000000014012E170(Queue_14012E170* pQueue, const Entries_14012E170* pEntries);   // 0x000000014012E170
String_14012EB10 sub_000000014047A260();   // 0x000000014047A260
// iblis: differs the string comes back by value, which passes the same hidden pointer as the verified view's argument
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0
extern char g_00000001418FA580[];   // 0x00000001418FA580
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct sub_000000014002CD60_Element { char szName[0x3F]; };
extern sub_000000014002CD60_Element g_0000000141D22240[8];   // 0x0000000141D22240
extern int g_0000000141C7909C;   // 0x0000000141C7909C

// A key file's name: the player's, the character's number when there is one, and the ending.
static __forceinline void FormatName(char* szPath, unsigned long long nSize, const char* szPlayer, const char* szId, const char* szEnding)
{
    if (szId)
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s%s", szPlayer, szId, szEnding);
    else
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s", szPlayer, szEnding);
}

// Writes the default keys to the player's key file and has the folder written. Off the settings folder the file is
// named after the character, and the older one without its number is dropped.
// 0x000000014012EB10
void sub_000000014012EB10()
{
    const unsigned long long nPlayer = static_cast<unsigned int>(g_PlayerIndex);
    const bool bOwnFolder = g_0000000141C7909C == 0;
    const char* const szPlayer = g_0000000141D22240[nPlayer].szName;
    File_14012EB10 tFile = static_cast<File_14012EB10&&>(bOwnFolder ? static_cast<Store_14012EB10*>(((void*)sub_0000000140759B70()))->sub_000000014075ABC0(nPlayer, szPlayer) : static_cast<Store_14012EB10*>(((void*)sub_0000000140759B70()))->sub_000000014075ABC0(nPlayer, "Settings"));
    const char* const szEnding = bOwnFolder ? ".key" : ".keyo";
    char szPath[0x30C];
    FormatName(szPath, sizeof(szPath), szPlayer, !bOwnFolder ? sub_000000014047A260().pData : "", szEnding);
    sub_0000000140080280(&tFile, tFile);
    Target_140080350* const pContents = tFile.pContents;
    sub_000000014012E170(reinterpret_cast<Queue_14012E170*>(sub_0000000140758CE0(pContents, szPath, false)), reinterpret_cast<const Entries_14012E170*>(g_00000001418FA580));
    sub_00000001407591F0(pContents, Handle_140080350(tFile));
    if (!bOwnFolder)
    {
        FormatName(szPath, sizeof(szPath), szPlayer, nullptr, szEnding);
        SaveFile_14012EB10* pOld = reinterpret_cast<SaveFile_14012EB10*>(sub_0000000140758E30(reinterpret_cast<Json_14012F310*>(pContents), szPath, true));
        if (pOld)
            pOld->Cancel();
    }
    LeaveCriticalSection(tFile.pSection);
}

#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1407CC1C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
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
struct File_1407CC1C0 : D2LockStrc
{
    RefCount_1407CC1C0* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_1407CC1C0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct OptionalShared_140095950;
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950
struct OptionalFile_1407CC1C0
{
    __declspec(align(8)) char aFile[sizeof(File_1407CC1C0)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_1407CC1C0& Get() { return *reinterpret_cast<File_1407CC1C0*>(aFile); }
    ~OptionalFile_1407CC1C0() { sub_0000000140095950(reinterpret_cast<OptionalShared_140095950*>(this)); }
};
struct Store_1407CC1C0
{
    OptionalFile_1407CC1C0 sub_00000001407CB6D0(int nFolder, const char* szName);   // 0x00000001407CB6D0
};
void* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140090FE0 does
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};
// The settings: a JSON document, built on first use.
struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};
__forceinline Object_00000001407C68F0* TheSettings()
{
    static Object_00000001407C68F0 s_tObject;
    return &s_tObject;
}
bool sub_00000001407C8A30(Object_00000001407C68F0* pJson, void* pData, void* pSize, void* pPath);   // 0x00000001407C8A30
void sub_00000001407C7430(Object_00000001407C68F0* pJson);   // 0x00000001407C7430
struct _RTL_SRWLOCK_STUB;
extern _RTL_SRWLOCK_STUB g_0000000141E2A180;   // 0x0000000141E2A180
struct SettingsLock_1407CC1C0
{
    __forceinline SettingsLock_1407CC1C0() { AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141E2A180)); }
    __forceinline ~SettingsLock_1407CC1C0() { ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(&g_0000000141E2A180)); }
};
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct SaveFile_1407CC1C0
{
    void* pLock;                            // 0x00
    void* pData;                            // 0x08
    void* pSize;                            // 0x10
};
SaveFile_1407CC1C0* sub_00000001407C9B70(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9B70
struct Mount_1407CC1C0
{
    char unknown[0x380];
    // Atomic: 0x1407B7C10 (0x00000001407B7C10) and 0x1407C9F30 (0x00000001407C9F30) write it with a locked exchange.
    std::atomic<unsigned int> nState;       // 0x380
    char pad384[0x390 - 0x384];
    bool bBusy;                             // 0x390
};

// Whether the mounted folder is still being worked on.
struct IsBusy_1407CC1C0
{
    __forceinline bool operator()(Target_140090FE0* pContents) const
    {
        const Mount_1407CC1C0* pMount = reinterpret_cast<const Mount_1407CC1C0*>(pContents);
        if (pMount->nState.load(std::memory_order_relaxed) == 1)
            return false;
        return pMount->bBusy;
    }
};
// Reads the settings' text, or sets the defaults.
struct ReadSettings_1407CC1C0
{
    __forceinline bool operator()(Target_140090FE0* pContents) const
    {
        SaveFile_1407CC1C0* pSave = sub_00000001407C9B70(pContents, "Settings.json", false);
        SettingsLock_1407CC1C0 tLock;
        if (pSave)
        {
            void* const pSize = pSave->pSize;
            if (pSize)
            {
                void* const pData = pSave->pData;
                if (sub_00000001407C8A30(TheSettings(), pData, pSize, const_cast<char*>("unknown file")))
                    return true;
            }
        }
        sub_00000001407C7430(TheSettings());
        return false;
    }
};
// Runs the visitor on the file's contents while it is locked.
template<class Visitor>
static __forceinline bool Run(File_1407CC1C0& tFile, Visitor tVisitor)
{
    sub_0000000140090F10(&tFile, tFile);
    const bool bResult = tVisitor(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
    return bResult;
}

// Reads the settings from their file, waiting until the folder isn't busy; the defaults, and false, when there is no
// folder, no file or no text that can be read.
// 0x00000001407CC1C0
bool sub_00000001407CC1C0()
{
    Store_1407CC1C0* pStore = static_cast<Store_1407CC1C0*>(sub_00000001407CA910());
    OptionalFile_1407CC1C0 tFile = pStore->sub_00000001407CB6D0(0, "Settings");
    if (!tFile.bHasValue)
    {
        SettingsLock_1407CC1C0 tLock;
        sub_00000001407C7430(TheSettings());
        return false;
    }
    while (Run(tFile.Get(), IsBusy_1407CC1C0()))
        Sleep(1);
    return Run(tFile.Get(), ReadSettings_1407CC1C0());
}

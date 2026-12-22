#include <atomic>
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1407C4E00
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
struct SaveMount_1407C9F30;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_1407C4E00 : D2LockStrc
{
    RefCount_1407C4E00* pRefCount;          // 0x08
    SaveMount_1407C9F30* pContents;              // 0x10
    File_1407C4E00(const File_1407C4E00& tOther)
    {
        pSection = tOther.pSection;
        pRefCount = tOther.pRefCount;
        if (pRefCount && !pRefCount->AddRefIfUsed())
            pSection = nullptr;
        pContents = tOther.pContents;
    }
    ~File_1407C4E00()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct OptionalShared_140095950;
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950
struct OptionalFile_1407C4E00
{
    __declspec(align(8)) char aFile[sizeof(File_1407C4E00)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline OptionalFile_1407C4E00() : bHasValue(false) {}
    __forceinline OptionalFile_1407C4E00(const File_1407C4E00& tFile) : bHasValue(true) { new (aFile) File_1407C4E00(tFile); }
    __forceinline File_1407C4E00& Get() { return *reinterpret_cast<File_1407C4E00*>(aFile); }
    void sub_00000001400967B0(OptionalFile_1407C4E00& tOther);   // 0x00000001400967B0
    __forceinline ~OptionalFile_1407C4E00() { sub_0000000140095950(reinterpret_cast<OptionalShared_140095950*>(this)); }
};
struct SaveFile_1407C4E00;
struct SaveMount_1407C9F30
{
    char unknown[0x380];
    std::atomic<unsigned int> nState;       // 0x380
    __forceinline unsigned int State() const { return nState.load(std::memory_order_relaxed); }
};
struct Status_1407C5D70
{
    int code;                               // 0x00
    int detail;                             // 0x04
};
extern void* g_0000000141E29F38;   // 0x0000000141E29F38
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140090FE0 does
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hObject, unsigned long nMilliseconds);
// What a save task works on; it can be handed to 0x1407CA390 to be tried again.
struct Job_1407C4E00 : Status_1407C5D70
{
    SaveFile_1407C4E00* pFile;                     // 0x08
    OptionalFile_1407C4E00 tFile;                  // 0x10
    int nKind;                              // 0x30
    __forceinline Job_1407C4E00(int nCode, int nWhat) : pFile(nullptr) { code = nCode; nKind = nWhat; }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_1407C4E00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_1407C4E00()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        aBuffer[0] = 0;
    }
    __forceinline ~String_1407C4E00()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long nCount, long* pPrevious);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
void sub_0000000140BD1C10(const char*, int, const char*, int, const char*, ...);   // 0x0000000140BD1C10
struct Saver_1407C4E00
{
    String_1407C4E00* pName;                       // 0x00
    String_1407C4E00* pPath;                       // 0x08
    Job_1407C4E00* pJob;                           // 0x10
    unsigned long long* pBytes;             // 0x18
    bool sub_00000001407C5010(SaveMount_1407C9F30* pMount);   // 0x00000001407C5010
};

// Runs the saver on the job's mount while it is locked.
static __forceinline bool Run(File_1407C4E00& tFile, Saver_1407C4E00 tSaver)
{
    sub_0000000140090F10(&tFile, tFile);
    const bool bSaved = tSaver.sub_00000001407C5010(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
    return bSaved;
}

static __forceinline bool IsBusy(const File_1407C4E00* pFile)
{
    return pFile->pContents && pFile->pContents->State() > 1;
}

// Saves a container: waits until its mount is free and it is this one's turn, then writes it while it is locked.
// 0x00000001407C4E00
bool sub_00000001407C4E00(File_1407C4E00* pFile)
{
    while (IsBusy(pFile))
        Sleep(1);
    WaitForSingleObject(g_0000000141E29F38, 0xFFFFFFFF);
    Job_1407C4E00 tJob(2, 4);
    OptionalFile_1407C4E00(*pFile).sub_00000001400967B0(tJob.tFile);
    String_1407C4E00 tName;
    String_1407C4E00 tPath;
    unsigned long long nBytes = 0;
    const bool bSaved = Run(tJob.tFile.Get(), Saver_1407C4E00{ &tName, &tPath, &tJob, &nBytes });
    ReleaseSemaphore(g_0000000141E29F38, 1, nullptr);
    sub_0000000140BD1C10("SaveContainerAsync", 4, "<>", 0, "Unmount of container: %s, finished.", tName.pData);
    return bSaved;
}

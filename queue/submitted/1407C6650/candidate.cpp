// iblis: std:c++17
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1407C6650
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
struct File_1407C6650 : D2LockStrc
{
    RefCount_1407C6650* pRefCount;          // 0x08
    SaveMount_1407C9F30* pContents;              // 0x10
    File_1407C6650(const File_1407C6650& tOther)
    {
        pSection = tOther.pSection;
        pRefCount = tOther.pRefCount;
        if (pRefCount && !pRefCount->AddRefIfUsed())
            pSection = nullptr;
        pContents = tOther.pContents;
    }
    ~File_1407C6650()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct OptionalShared_140095950;
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950
struct OptionalFile_1407C6650
{
    __declspec(align(8)) char aFile[sizeof(File_1407C6650)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline OptionalFile_1407C6650() : bHasValue(false) {}
    __forceinline OptionalFile_1407C6650(const File_1407C6650& tFile) : bHasValue(true) { new (aFile) File_1407C6650(tFile); }
    __forceinline File_1407C6650& Get() { return *reinterpret_cast<File_1407C6650*>(aFile); }
    void sub_00000001400967B0(OptionalFile_1407C6650& tOther);   // 0x00000001400967B0
    __forceinline ~OptionalFile_1407C6650() { sub_0000000140095950(reinterpret_cast<OptionalShared_140095950*>(this)); }
};
struct SaveFile_1407C6650;
struct SaveMount_1407C9F30
{
    char unknown[0x380];
    unsigned int nState;                    // 0x380
};
struct Status_1407C5D70
{
    int code;                               // 0x00
    int detail;                             // 0x04
};
struct SaveSystem_1407B7C10;
int sub_00000001407B7C10(SaveSystem_1407B7C10* pSave, int nMode);   // 0x00000001407B7C10
void sub_00000001407CA5E0(SaveMount_1407C9F30*, Status_1407C5D70*, const char*);   // 0x00000001407CA5E0
void sub_00000001407CA390(Status_1407C5D70* pStatus);   // 0x00000001407CA390
int sub_00000001407C5380(SaveFile_1407C6650* pFile, SaveMount_1407C9F30* pMount);   // 0x00000001407C5380
// iblis: differs the same object, seen through the types this unit names
extern void* g_0000000141E29F38;   // 0x0000000141E29F38
struct Operation_1407C5D70
{
    SaveMount_1407C9F30* mount;             // 0x00
    Status_1407C5D70* status;               // 0x08
    bool active;                            // 0x10
    __forceinline ~Operation_1407C5D70();
};
void sub_00000001407C5D70(Operation_1407C5D70* self);   // 0x00000001407C5D70
__forceinline Operation_1407C5D70::~Operation_1407C5D70() { sub_00000001407C5D70(this); }
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140090FE0 does
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hObject, unsigned long nMilliseconds);
// What a save task works on; it can be handed to 0x1407CA390 to be tried again.
struct Job_1407C6650 : Status_1407C5D70
{
    SaveFile_1407C6650* pFile;                     // 0x08
    OptionalFile_1407C6650 tFile;                  // 0x10
    int nKind;                              // 0x30
    __forceinline Job_1407C6650(int nCode, int nWhat) : pFile(nullptr) { code = nCode; nKind = nWhat; }
};

// Mounts the save and loads the one file.
static __forceinline bool Load(SaveMount_1407C9F30* pMount, Job_1407C6650& tJob)
{
    Operation_1407C5D70 tOperation = { pMount, &tJob, true };
    tJob.detail = sub_00000001407B7C10(reinterpret_cast<SaveSystem_1407B7C10*>(pMount), 2);
    if (tJob.detail)
    {
        sub_00000001407CA5E0(pMount, &tJob, "OnMount");
        if (tJob.detail == 4)
            sub_00000001407CA390(&tJob);
        return false;
    }
    tJob.detail = sub_00000001407C5380(tJob.pFile, pMount);
    if (tJob.detail)
    {
        sub_00000001407CA5E0(pMount, &tJob, "OnLoadFileFailed");
        return false;
    }
    return true;
}
struct LoadTask_1407C6650
{
    void* pVtbl;                            // 0x00
    SaveFile_1407C6650* pFile;                     // 0x08
    File_1407C6650 tFile;                          // 0x10
};

// The body of a load task: waits its turn, then loads the task's file while the mount is locked.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x00000001407C6650
bool sub_00000001407C6650(LoadTask_1407C6650* pTask)
{
    ParamHold<LoadTask_1407C6650*> t_pTask(pTask);
    SaveFile_1407C6650* const pSave = t_pTask.v->pFile;
    File_1407C6650 tOwn = t_pTask.v->tFile;
    WaitForSingleObject(g_0000000141E29F38, 0xFFFFFFFF);
    Job_1407C6650 tJob(0, 2);
    OptionalFile_1407C6650(tOwn).sub_00000001400967B0(tJob.tFile);
    tJob.pFile = pSave;
    sub_0000000140090F10(&tJob.tFile.Get(), tJob.tFile.Get());
    const bool bLoaded = Load(tJob.tFile.Get().pContents, tJob);
    LeaveCriticalSection(tJob.tFile.Get().pSection);
    return bLoaded;
}

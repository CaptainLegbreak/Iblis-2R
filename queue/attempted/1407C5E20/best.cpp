extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long nCount, long* pPrevious);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char buffer[16];                        // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct SaveFile_1407C5E20;
struct SaveMount_1407C9F30
{
    char unknown[0x38];
    const char* text;                       // 0x38
    unsigned long long length;              // 0x40
    char pad048[0x360 - 0x48];
    SaveFile_1407C5E20** pFiles;            // 0x360
    unsigned long long nFiles;              // 0x368
    struct Files_1407C5E20
    {
        SaveFile_1407C5E20** pFirst;
        unsigned long long nCount;
        SaveFile_1407C5E20** begin() { return pFirst; }
        SaveFile_1407C5E20** end() { return pFirst + nCount; }
    };
    __forceinline Files_1407C5E20& Files() { return *reinterpret_cast<Files_1407C5E20*>(&pFiles); }
};
struct Status_1407C5D70
{
    int code;                               // 0x00
    int detail;                             // 0x04
};
struct SaveSystem_1407B7C10;
int sub_00000001407B7C10(SaveSystem_1407B7C10* pSave, int nMode);   // 0x00000001407B7C10
bool sub_00000001407C9F30(SaveMount_1407C9F30* pMount);   // 0x00000001407C9F30
void sub_00000001407CA5E0(SaveMount_1407C9F30*, Status_1407C5D70*, const char*);   // 0x00000001407CA5E0
void sub_00000001407CA390(Status_1407C5D70* pStatus);   // 0x00000001407CA390
int sub_00000001407C5380(SaveFile_1407C5E20* pFile, SaveMount_1407C9F30* pMount);   // 0x00000001407C5380
extern void* g_0000000141E29F38;   // 0x0000000141E29F38
struct Operation_1407C5D70
{
    SaveMount_1407C9F30* mount;             // 0x00
    Status_1407C5D70* status;               // 0x08
    bool active;                            // 0x10
};
// Ends the operation: takes the mount down, frees a waiter and reports what went wrong. The original has this body of
// 0x1407C5D70 inlined where all went well, and calls it on the failures.
static __forceinline void End(Operation_1407C5D70* self)
{
    if (self->active)
    {
        String_140035890 path;
        sub_000000014005CDA0(&path, self->mount->text, self->mount->length);
        sub_00000001407C9F30(self->mount);
        ReleaseSemaphore(g_0000000141E29F38, 1, nullptr);
        if (self->status->detail)
            sub_00000001407CA5E0(self->mount, self->status, "OnUnmountFailed");
        if ((path.nCapacity & 0x8000000000000000ull) == 0)
        {
            auto data = path.pData;
            sub_0000000140BB4BD0()->Free(data);
        }
    }
}
// 0x00000001407C5D70
__declspec(noinline) void sub_00000001407C5D70(Operation_1407C5D70* self)
{
    End(self);
}

struct File_1407C5E20 : D2LockStrc
{
    void* pRefCount;                        // 0x08
    SaveMount_1407C9F30* pMount;            // 0x10
};

// Mounts the save and loads each of its files, stopping at the first that fails; whatever happened, the mount is
// taken down again before the lock is left.
static __forceinline bool Load(SaveMount_1407C9F30* pMount, Status_1407C5D70& tStatus)
{
    Operation_1407C5D70 tOperation = { pMount, &tStatus, true };
    tStatus.detail = sub_00000001407B7C10(reinterpret_cast<SaveSystem_1407B7C10*>(pMount), 2);
    if (tStatus.detail)
    {
        sub_00000001407CA5E0(pMount, &tStatus, "OnMount");
        if (tStatus.detail == 4)
            sub_00000001407CA390(&tStatus);
        sub_00000001407C5D70(&tOperation);
        return false;
    }
    for (SaveFile_1407C5E20* pFile : pMount->Files())
    {
        tStatus.detail = sub_00000001407C5380(pFile, pMount);
        if (tStatus.detail)
        {
            sub_00000001407CA5E0(pMount, &tStatus, "OnLoadFileFailed");
            sub_00000001407C5D70(&tOperation);
                return false;
        }
    }
    End(&tOperation);
    return true;
}

// 0x00000001407C5E20
bool sub_00000001407C5E20(File_1407C5E20* pFile, Status_1407C5D70* pStatus)
{
    sub_0000000140090F10(D2FileTimeStrc(), *pFile);
    bool bLoaded = false;
    if (Load(pFile->pMount, *pStatus))
        bLoaded = true;
    LeaveCriticalSection(pFile->pSection);
    return bLoaded;
}

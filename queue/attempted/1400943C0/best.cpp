extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1400943C0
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
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
struct Target_140090FE0;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_1400943C0 : D2LockStrc
{
    RefCount_1400943C0* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_1400943C0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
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
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct SaveFile_1400943C0
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    char aUnk18[0x40];                      // 0x18
    int nState;                             // 0x58
    __forceinline void Cancel()
    {
        AcquireSRWLockExclusive(this);
        nState = 5;
        p10 = nullptr;
        ReleaseSRWLockExclusive(this);
    }
};
struct OptionalShared_140095950;
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950
struct OptionalFile_1400943C0
{
    __declspec(align(8)) char aFile[sizeof(File_1400943C0)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_1400943C0& Get() { return *reinterpret_cast<File_1400943C0*>(aFile); }
    ~OptionalFile_1400943C0() { sub_0000000140095950(reinterpret_cast<OptionalShared_140095950*>(this)); }
};
struct Store_1400943C0
{
    OptionalFile_1400943C0 sub_00000001407CB6D0(int nFolder, const char* szName);   // 0x00000001407CB6D0
};
void* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10
SaveFile_1400943C0* sub_00000001407C9B70(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9B70
struct Handle_140090FE0
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_1400943C0* pRep;               // 0x08
    Target_140090FE0* pTarget;                // 0x10
    Handle_140090FE0(const File_1400943C0& tFile)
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
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_1400943C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_1400943C0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000F) { aBuffer[0] = 0; }
    __forceinline String_1400943C0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength); }
    __forceinline ~String_1400943C0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct Filter_1400943C0
{
    const char* szName;                     // 0x00
    void sub_0000000140093350(const String_1400943C0& tText);   // 0x0000000140093350
    bool sub_00000001400943C0();
};

// Deletes the filter's file from the settings folder and clears the filter; false when there is no such folder.
// 0x00000001400943C0
bool Filter_1400943C0::sub_00000001400943C0()
{
    Store_1400943C0* pStore = static_cast<Store_1400943C0*>(sub_00000001407CA910());
    OptionalFile_1400943C0 tFile = pStore->sub_00000001407CB6D0(0, "Settings");
    if (!tFile.bHasValue)
        return false;
    {
        sub_0000000140090F10(D2FileTimeStrc(), tFile.Get());
        Target_140090FE0* pContents = tFile.Get().pContents;
        {
            String_1400943C0 tPath;
            sub_000000014005EDE0(&tPath, "%s%s", szName, ".fltr");
            SaveFile_1400943C0* pSave = sub_00000001407C9B70(pContents, tPath.pData, true);
            if (pSave)
            {
                pSave->Cancel();
                sub_00000001407C9F90(pContents, Handle_140090FE0(tFile.Get()));
            }
        }
        LeaveCriticalSection(tFile.Get().pSection);
    }
    sub_0000000140093350(String_1400943C0(g_00000001415F6C40, 0));
    return true;
}

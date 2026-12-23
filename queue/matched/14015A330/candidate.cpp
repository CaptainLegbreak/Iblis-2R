extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14015A330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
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
struct Json_14015A330;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14015A330 : D2LockStrc
{
    RefCount_14015A330* pRefCount;          // 0x08
    Json_14015A330* pContents;              // 0x10
    ~File_14015A330()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Entry_14015A330
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    unsigned long long nSize;               // 0x10
};
struct OptionalShared_140095950;
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950
struct OptionalFile_14015A330
{
    __declspec(align(8)) char aFile[sizeof(File_14015A330)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_14015A330& Get() { return *reinterpret_cast<File_14015A330*>(aFile); }
    ~OptionalFile_14015A330() { sub_0000000140095950(reinterpret_cast<OptionalShared_140095950*>(this)); }
};
struct Store_14015A330
{
    OptionalFile_14015A330 sub_00000001407CB6D0(int nFolder, const char* szName);   // 0x00000001407CB6D0
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10
Entry_14015A330* sub_00000001407C9B70(Json_14015A330* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9B70
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// Whether the player's settings folder has a key file of its own that isn't empty.
// 0x000000014015A330
bool sub_000000014015A330()
{
    const int nPlayer = g_PlayerIndex;
    Store_14015A330* pStore = static_cast<Store_14015A330*>(((void*)sub_00000001407CA910()));
    OptionalFile_14015A330 tFile = pStore->sub_00000001407CB6D0(nPlayer, "Settings");
    if (tFile.bHasValue)
    {
        sub_0000000140090F10(D2FileTimeStrc(), tFile.Get());
        Entry_14015A330* pEntry = sub_00000001407C9B70(tFile.Get().pContents, "Custom.key", false);
        const bool bFound = pEntry && pEntry->nSize > 0;
        LeaveCriticalSection(tFile.Get().pSection);
        return bFound;
    }
    return false;
}

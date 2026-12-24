extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14012F310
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
struct Json_14012F310;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14012F310 : D2LockStrc
{
    RefCount_14012F310* pRefCount;          // 0x08
    Json_14012F310* pContents;              // 0x10
    ~File_14012F310()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Entry_14012F310
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    unsigned long long nSize;               // 0x10
};
struct OptionalShared_140085030;
void sub_0000000140085030(OptionalShared_140085030* pOptional);   // 0x0000000140085030
struct OptionalFile_14012F310
{
    __declspec(align(8)) char aFile[sizeof(File_14012F310)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_14012F310& Get() { return *reinterpret_cast<File_14012F310*>(aFile); }
    ~OptionalFile_14012F310() { sub_0000000140085030(reinterpret_cast<OptionalShared_140085030*>(this)); }
};
struct Store_14012F310
{
    OptionalFile_14012F310 sub_000000014075A9E0(int nFolder, const char* szName);   // 0x000000014075A9E0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140080280
Entry_14012F310* sub_0000000140758E30(Json_14012F310* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30
extern int g_PlayerIndex;   // 0x0000000141DD2314

// Whether the player's settings folder has a key file of its own that isn't empty.
// 0x000000014012F310
bool sub_000000014012F310()
{
    const int nPlayer = g_PlayerIndex;
    Store_14012F310* pStore = static_cast<Store_14012F310*>(((void*)sub_0000000140759B70()));
    OptionalFile_14012F310 tFile = pStore->sub_000000014075A9E0(nPlayer, "Settings");
    if (tFile.bHasValue)
    {
        sub_0000000140080280(D2FileTimeStrc(), tFile.Get());
        Entry_14012F310* pEntry = sub_0000000140758E30(tFile.Get().pContents, "Custom.key", false);
        const bool bFound = pEntry && pEntry->nSize > 0;
        LeaveCriticalSection(tFile.Get().pSection);
        return bFound;
    }
    return false;
}

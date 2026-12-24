extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140082070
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
struct Json_140082070;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_140082070 : D2LockStrc
{
    RefCount_140082070* pRefCount;          // 0x08
    Json_140082070* pContents;              // 0x10
    ~File_140082070()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140082070
{
    File_140082070 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140080280

struct Filters_140082070;
struct Access_140082070
{
    File_140082070* pFile;                  // 0x00
    Filters_140082070* pFilters;            // 0x08
    void sub_0000000140082120(Json_140082070* pContents);   // 0x0000000140082120
};
extern bool g_0000000141DD23AB;   // 0x0000000141DD23AB

// Hands the settings file's contents to the filters while the file is locked.
// 0x0000000140082070
void sub_0000000140082070(Filters_140082070* pFilters)
{
    if (g_0000000141DD23AB)
    {
        Store_140082070* pStore = static_cast<Store_140082070*>(((void*)sub_0000000140759B70()));
        File_140082070 tFile = pStore->sub_000000014075ABC0(0, "Settings");
        Access_140082070 tAccess = { &tFile, pFilters };
        sub_0000000140080280(D2FileTimeStrc(), tFile);
        tAccess.sub_0000000140082120(tFile.pContents);
        LeaveCriticalSection(tFile.pSection);
    }
}

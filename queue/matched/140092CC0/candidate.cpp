extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140092CC0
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
struct Json_140092CC0;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_140092CC0 : D2LockStrc
{
    RefCount_140092CC0* pRefCount;          // 0x08
    Json_140092CC0* pContents;              // 0x10
    ~File_140092CC0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140092CC0
{
    File_140092CC0 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10

struct Filters_140092CC0;
struct Access_140092CC0
{
    File_140092CC0* pFile;                  // 0x00
    Filters_140092CC0* pFilters;            // 0x08
    void sub_0000000140092D70(Json_140092CC0* pContents);   // 0x0000000140092D70
};
extern bool g_0000000141EC1683;   // 0x0000000141EC1683

// Hands the settings file's contents to the filters while the file is locked.
// 0x0000000140092CC0
void sub_0000000140092CC0(Filters_140092CC0* pFilters)
{
    if (g_0000000141EC1683)
    {
        Store_140092CC0* pStore = static_cast<Store_140092CC0*>(((void*)sub_00000001407CA910()));
        File_140092CC0 tFile = pStore->sub_00000001407CB8B0(0, "Settings");
        Access_140092CC0 tAccess = { &tFile, pFilters };
        sub_0000000140090F10(D2FileTimeStrc(), tFile);
        tAccess.sub_0000000140092D70(tFile.pContents);
        LeaveCriticalSection(tFile.pSection);
    }
}

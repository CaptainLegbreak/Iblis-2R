extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1407CC450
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
struct Json_1407CC450;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_1407CC450 : D2LockStrc
{
    RefCount_1407CC450* pRefCount;          // 0x08
    Json_1407CC450* pContents;              // 0x10
    ~File_1407CC450()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_1407CC450
{
    File_1407CC450 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10

struct Access_1407CC450
{
    int& nValue;                            // 0x00
    File_1407CC450* pFile;                  // 0x08
    void sub_00000001407CC510(Json_1407CC450* pContents);   // 0x00000001407CC510
};
extern bool g_0000000141EF7037;   // 0x0000000141EF7037

// Hands a value to the settings file's contents while the file is locked; false when the store isn't up.
// 0x00000001407CC450
bool sub_00000001407CC450(int nValue)
{
    if (!g_0000000141EF7037)
        return false;
    Store_1407CC450* pStore = static_cast<Store_1407CC450*>(((void*)sub_00000001407CA910()));
    File_1407CC450 tFile = pStore->sub_00000001407CB8B0(0, "Settings");
    Access_1407CC450 tAccess = { nValue, &tFile };
    sub_0000000140090F10(D2FileTimeStrc(), tFile);
    tAccess.sub_00000001407CC510(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
    return true;
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14075B530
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
struct Json_14075B530;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14075B530 : D2LockStrc
{
    RefCount_14075B530* pRefCount;          // 0x08
    Json_14075B530* pContents;              // 0x10
    ~File_14075B530()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_14075B530
{
    File_14075B530 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140080280

struct Access_14075B530
{
    int& nValue;                            // 0x00
    File_14075B530* pFile;                  // 0x08
    void sub_000000014075B5F0(Json_14075B530* pContents);   // 0x000000014075B5F0
};
extern bool g_0000000141E07BCF;   // 0x0000000141E07BCF

// Hands a value to the settings file's contents while the file is locked; false when the store isn't up.
// 0x000000014075B530
bool sub_000000014075B530(int nValue)
{
    if (!g_0000000141E07BCF)
        return false;
    Store_14075B530* pStore = static_cast<Store_14075B530*>(((void*)sub_0000000140759B70()));
    File_14075B530 tFile = pStore->sub_000000014075ABC0(0, "Settings");
    Access_14075B530 tAccess = { nValue, &tFile };
    sub_0000000140080280(D2FileTimeStrc(), tFile);
    tAccess.sub_000000014075B5F0(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
    return true;
}

// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14014EA40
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
struct Target_140090FE0;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14014EA40 : D2LockStrc
{
    RefCount_14014EA40* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    File_14014EA40(File_14014EA40&& tOther)
    {
        pSection = tOther.pSection;
        pRefCount = tOther.pRefCount;
        tOther.pSection = nullptr;
        tOther.pRefCount = nullptr;
        pContents = tOther.pContents;
    }
    ~File_14014EA40()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_14014EA40
{
    File_14014EA40 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
static __forceinline Store_14014EA40* GetStore() { return static_cast<Store_14014EA40*>(((void*)sub_00000001407CA910())); }
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140090FE0 does
struct sub_000000014002CEB0_Element { char szName[0x3F]; };
extern sub_000000014002CEB0_Element g_0000000141E11470[8];   // 0x0000000141E11470
extern int g_0000000141D68240;   // 0x0000000141D68240
struct Loader_14014EA40
{
    const char*& szName;                    // 0x00
    bool& bOwnFolder;                       // 0x08
    File_14014EA40* pFile;                  // 0x10
    void sub_000000014014EBF0(Target_140090FE0* pContents);   // 0x000000014014EBF0
};
void sub_000000014014E8F0();   // 0x000000014014E8F0

// Runs the loader on the file's contents while it is locked.
static __forceinline void Run(File_14014EA40& tFile, Loader_14014EA40 tLoader)
{
    sub_0000000140090F10(&tFile, tFile);
    tLoader.sub_000000014014EBF0(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
}

// Loads what the player's file holds, from the folder of that player's name or from the settings folder.
// 0x000000014014EA40
void sub_000000014014EA40(unsigned int nPlayer)
{
    const char* szName = g_0000000141E11470[nPlayer].szName;
    bool bOwnFolder = g_0000000141D68240 == 0;
    File_14014EA40 tFile = static_cast<File_14014EA40&&>(bOwnFolder ? GetStore()->sub_00000001407CB8B0(nPlayer, szName) : GetStore()->sub_00000001407CB8B0(nPlayer, "Settings"));
    Run(tFile, Loader_14014EA40{ szName, bOwnFolder, &tFile });
    sub_000000014014E8F0();
}

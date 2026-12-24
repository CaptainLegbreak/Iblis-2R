// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140123720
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
struct Target_140080350;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_140123720 : D2LockStrc
{
    RefCount_140123720* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    File_140123720(File_140123720&& tOther)
    {
        pSection = tOther.pSection;
        pRefCount = tOther.pRefCount;
        tOther.pSection = nullptr;
        tOther.pRefCount = nullptr;
        pContents = tOther.pContents;
    }
    ~File_140123720()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140123720
{
    File_140123720 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
static __forceinline Store_140123720* GetStore() { return static_cast<Store_140123720*>(((void*)sub_0000000140759B70())); }
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140080350 does
struct sub_000000014002CD60_Element { char szName[0x3F]; };
extern sub_000000014002CD60_Element g_0000000141D22240[8];   // 0x0000000141D22240
extern int g_0000000141C7909C;   // 0x0000000141C7909C
struct Loader_140123720
{
    const char*& szName;                    // 0x00
    bool& bOwnFolder;                       // 0x08
    File_140123720* pFile;                  // 0x10
    void sub_00000001401238D0(Target_140080350* pContents);   // 0x00000001401238D0
};
void sub_00000001401235D0();   // 0x00000001401235D0

// Runs the loader on the file's contents while it is locked.
static __forceinline void Run(File_140123720& tFile, Loader_140123720 tLoader)
{
    sub_0000000140080280(&tFile, tFile);
    tLoader.sub_00000001401238D0(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
}

// Loads what the player's file holds, from the folder of that player's name or from the settings folder.
// 0x0000000140123720
void sub_0000000140123720(unsigned int nPlayer)
{
    const char* szName = g_0000000141D22240[nPlayer].szName;
    bool bOwnFolder = g_0000000141C7909C == 0;
    File_140123720 tFile = static_cast<File_140123720&&>(bOwnFolder ? GetStore()->sub_000000014075ABC0(nPlayer, szName) : GetStore()->sub_000000014075ABC0(nPlayer, "Settings"));
    Run(tFile, Loader_140123720{ szName, bOwnFolder, &tFile });
    sub_00000001401235D0();
}

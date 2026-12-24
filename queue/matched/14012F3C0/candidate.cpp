extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14012F3C0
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
struct Target_140080350;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14012F3C0 : D2LockStrc
{
    RefCount_14012F3C0* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_14012F3C0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_14012F3C0
{
    File_14012F3C0 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140080280
struct Queue_14012E170;
struct Entries_14012E170 { unsigned char aData[0x564]; };
struct Buffer_14075C6F0;
Buffer_14075C6F0* sub_0000000140758CE0(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758CE0
void sub_000000014012E170(Queue_14012E170* pQueue, const Entries_14012E170* pEntries);   // 0x000000014012E170
struct Handle_140080350
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_14012F3C0* pRep;               // 0x08
    Target_140080350* pTarget;                // 0x10
    Handle_140080350(const File_14012F3C0& tFile)
    {
        pLock = tFile.pSection;
        pRep = tFile.pRefCount;
        if (pRep && !pRep->AddRefIfUsed())
            pLock = nullptr;
        pTarget = tFile.pContents;
    }
    Handle_140080350(const Handle_140080350& tOther);
};
void sub_00000001407591F0(Target_140080350* pTarget, Handle_140080350 tHandle);   // 0x00000001407591F0
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_00000001418F9F30[];   // 0x00000001418F9F30
extern char g_00000001418FA580[];   // 0x00000001418FA580

// Puts the default keys in place and into the player's own key file, then has the settings folder written.
// 0x000000014012F3C0
void sub_000000014012F3C0()
{
    const int nPlayer = g_PlayerIndex;
    Store_14012F3C0* pStore = static_cast<Store_14012F3C0*>(((void*)sub_0000000140759B70()));
    File_14012F3C0 tFile = pStore->sub_000000014075ABC0(nPlayer, "Settings");
    sub_0000000140080280(D2FileTimeStrc(), tFile);
    Queue_14012E170* pQueue = reinterpret_cast<Queue_14012E170*>(sub_0000000140758CE0(tFile.pContents, "Custom.key", false));
    memcpy(g_00000001418F9F30, g_00000001418FA580, sizeof(Entries_14012E170));
    sub_000000014012E170(pQueue, reinterpret_cast<const Entries_14012E170*>(g_00000001418F9F30));
    LeaveCriticalSection(tFile.pSection);
    sub_0000000140080280(D2FileTimeStrc(), tFile);
    Target_140080350* pContents = tFile.pContents;
    sub_00000001407591F0(pContents, Handle_140080350(tFile));
    LeaveCriticalSection(tFile.pSection);
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14015A3E0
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
struct File_14015A3E0 : D2LockStrc
{
    RefCount_14015A3E0* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_14015A3E0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_14015A3E0
{
    File_14015A3E0 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10
struct Queue_140159190;
struct Entries_140159190 { unsigned char aData[0x564]; };
struct Buffer_1407CD630;
Buffer_1407CD630* sub_00000001407C9A20(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9A20
void sub_0000000140159190(Queue_140159190* pQueue, const Entries_140159190* pEntries);   // 0x0000000140159190
struct Handle_140090FE0
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_14015A3E0* pRep;               // 0x08
    Target_140090FE0* pTarget;                // 0x10
    Handle_140090FE0(const File_14015A3E0& tFile)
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
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_00000001419E8F90[];   // 0x00000001419E8F90
extern char g_00000001419E95F0[];   // 0x00000001419E95F0

// Puts the default keys in place and into the player's own key file, then has the settings folder written.
// 0x000000014015A3E0
void sub_000000014015A3E0()
{
    const int nPlayer = g_PlayerIndex;
    Store_14015A3E0* pStore = static_cast<Store_14015A3E0*>(((void*)sub_00000001407CA910()));
    File_14015A3E0 tFile = pStore->sub_00000001407CB8B0(nPlayer, "Settings");
    sub_0000000140090F10(D2FileTimeStrc(), tFile);
    Queue_140159190* pQueue = reinterpret_cast<Queue_140159190*>(sub_00000001407C9A20(tFile.pContents, "Custom.key", false));
    memcpy(g_00000001419E8F90, g_00000001419E95F0, sizeof(Entries_140159190));
    sub_0000000140159190(pQueue, reinterpret_cast<const Entries_140159190*>(g_00000001419E8F90));
    LeaveCriticalSection(tFile.pSection);
    sub_0000000140090F10(D2FileTimeStrc(), tFile);
    Target_140090FE0* pContents = tFile.pContents;
    sub_00000001407C9F90(pContents, Handle_140090FE0(tFile));
    LeaveCriticalSection(tFile.pSection);
}

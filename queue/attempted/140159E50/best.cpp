extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140159E50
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
struct File_140159E50 : D2LockStrc
{
    RefCount_140159E50* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_140159E50()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140159E50
{
    File_140159E50 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
void* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140090FE0 does
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct SharedBuffer_1401592F0;
#pragma pack(push, 1)
struct D2UnknownStrc
{
    int n0;                                 // 0x00
    unsigned short n4;                      // 0x04
    int n6;                                 // 0x06
};
struct Binding
{
    unsigned action;                        // 0x00
    unsigned short key;                     // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)
SharedBuffer_1401592F0* sub_00000001407C9B70(Target_140090FE0* pContents, const char* szName, bool bQuiet);   // 0x00000001407C9B70
bool sub_00000001401592F0(SharedBuffer_1401592F0* pSource, D2UnknownStrc* pBindings, const D2UnknownStrc* pDefaults);   // 0x00000001401592F0
extern char g_00000001419E8F90[];   // 0x00000001419E8F90
extern char g_00000001419E8430[];   // 0x00000001419E8430
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct sub_000000014002CEB0_Element { char szName[0x3F]; };
extern sub_000000014002CEB0_Element g_0000000141E11470[8];   // 0x0000000141E11470
extern int g_0000000141D68240;   // 0x0000000141D68240
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AA810();   // 0x00000001400AA810
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
// iblis: differs the setting's value comes back in eax from the last call inside
void sub_00000001401590D0();   // 0x00000001401590D0
void sub_000000014015A2D0(int nMode);   // 0x000000014015A2D0
void sub_0000000140159B30();   // 0x0000000140159B30
struct Loader_140159E50
{
    bool& bOwnFolder;                       // 0x00
    const char*& szPlayer;                  // 0x08
    bool& bChanged;                         // 0x10
    int& nMode;                             // 0x18
    bool sub_000000014015A110(Target_140090FE0* pContents);   // 0x000000014015A110
};
// Runs the loader on the file's contents while it is locked.
static __forceinline bool Run(File_140159E50& tFile, Loader_140159E50 tLoader)
{
    sub_0000000140090F10(&tFile, tFile);
    const bool bResult = tLoader.sub_000000014015A110(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
    return bResult;
}
static __forceinline Store_140159E50* GetStore() { return static_cast<Store_140159E50*>(sub_00000001407CA910()); }

// A fixed key of the controller panel.
struct FixedKey_140159E50
{
    unsigned action;                        // 0x00
    unsigned short key;                     // 0x04
    unsigned mode;                          // 0x08
};
extern FixedKey_140159E50 g_00000001419E7DC0[15];   // 0x00000001419E7DC0
extern Binding g_00000001419E7830[138];   // 0x00000001419E7830
extern bool g_0000000141EDADBF;   // 0x0000000141EDADBF
extern unsigned g_0000000141EDADC8;   // 0x0000000141EDADC8
struct Callback_140528150
{
    int nId;                                // 0x00
    bool (*pfnCallback)();                  // 0x08
};
extern Callback_140528150 g_00000001419E77F0[4];   // 0x00000001419E77F0
extern Callback_140528150 g_0000000141A44E40[4];   // 0x0000000141A44E40
extern Callback_140528150 g_0000000141A44E80[13];   // 0x0000000141A44E80
void sub_0000000140089B40(int nId, bool (*pfnCallback)());   // 0x0000000140089B40
void sub_0000000140655FD0();   // 0x0000000140655FD0
void sub_0000000140528150();   // 0x0000000140528150
void sub_0000000140089DC0(const void* pTable, int nCount, int nFlags);   // 0x0000000140089DC0
bool sub_000000014015C0B0(unsigned action, unsigned mode);   // 0x000000014015C0B0
struct Action_140159E50
{
    char unk0x00[0x12];
    bool bBound;                            // 0x12
    char unk0x13[0x18 - 0x13];
};
extern Action_140159E50 g_00000001419912E0[0x45];   // 0x00000001419912E0

// Sets up the player's keys: reads the ones from the settings folder and then the player's own file, writes them back
// when they changed, fills the fixed table, registers the key callbacks once and marks which actions have a key.
// 0x0000000140159E50
void sub_0000000140159E50()
{
    {
        const int nPlayer = g_PlayerIndex;
        Store_140159E50* pStore = GetStore();
        File_140159E50 tFile = pStore->sub_00000001407CB8B0(nPlayer, "Settings");
        sub_0000000140090F10(&tFile, tFile);
        SharedBuffer_1401592F0* pBuffer = sub_00000001407C9B70(tFile.pContents, "Custom.key", false);
        sub_00000001401592F0(pBuffer, reinterpret_cast<D2UnknownStrc*>(g_00000001419E8F90), reinterpret_cast<const D2UnknownStrc*>(g_00000001419E8430));
        LeaveCriticalSection(tFile.pSection);
    }
    bool bOwnFolder = g_0000000141D68240 == 0;
    const unsigned int nPlayer = g_PlayerIndex;
    bool bChanged = false;
    const char* szPlayer = g_0000000141E11470[nPlayer].szName;
    int nMode = sub_0000000140823E40(sub_00000001400AA810());
    File_140159E50 tFile = GetStore()->sub_00000001407CB8B0(nPlayer, bOwnFolder ? szPlayer : "Settings");
    if (Run(tFile, Loader_140159E50{ bOwnFolder, szPlayer, bChanged, nMode }))
    {
        sub_00000001401590D0();
        if (bChanged)
            sub_0000000140159B30();
    }
    else
    {
        sub_000000014015A2D0(nMode);
        sub_0000000140159B30();
    }
    memset(g_00000001419E7830, 0, sizeof(g_00000001419E7830));
    Binding* pBinding = g_00000001419E7830;
    const FixedKey_140159E50* pFixed = g_00000001419E7DC0;
    for (int i = 0; i < 138; ++i, ++pBinding, ++pFixed)
    {
        if (static_cast<unsigned int>(i) < 15)
        {
            const unsigned short nKey = pFixed->key;
            pBinding->action = pFixed->action;
            pBinding->mode = pFixed->mode;
            pBinding->key = nKey;
        }
        else
            pBinding->key = 0xFFFF;
    }
    g_0000000141EDADC8 = 1;
    if (!g_0000000141EDADBF)
    {
        g_0000000141EDADBF = true;
        const Callback_140528150* pCallback = g_00000001419E77F0;
        unsigned long long nLeft = 4;
        while (nLeft--)
        {
            sub_0000000140089B40(pCallback->nId, pCallback->pfnCallback);
            ++pCallback;
        }
        sub_0000000140655FD0();
        sub_0000000140528150();
        sub_0000000140089DC0(g_0000000141A44E80, 13, 2);
        sub_0000000140089DC0(g_0000000141A44E40, 4, 2);
    }
    for (unsigned int i = 0; i < 0x45; ++i)
        g_00000001419912E0[i].bBound = sub_000000014015C0B0(i, 1) || sub_000000014015C0B0(i, 0);
}

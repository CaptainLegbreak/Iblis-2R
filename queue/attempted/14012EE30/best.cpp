extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14012EE30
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
struct File_14012EE30 : D2LockStrc
{
    RefCount_14012EE30* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_14012EE30()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_14012EE30
{
    File_14012EE30 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
void* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140080350 does
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct SharedBuffer_14012E2D0;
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
SharedBuffer_14012E2D0* sub_0000000140758E30(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30
bool sub_000000014012E2D0(SharedBuffer_14012E2D0* pSource, D2UnknownStrc* pBindings, const D2UnknownStrc* pDefaults);   // 0x000000014012E2D0
extern char g_00000001418F9F30[];   // 0x00000001418F9F30
extern char g_00000001418F93D0[];   // 0x00000001418F93D0
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct sub_000000014002CD60_Element { char szName[0x3F]; };
extern sub_000000014002CD60_Element g_0000000141D22240[8];   // 0x0000000141D22240
extern int g_0000000141C7909C;   // 0x0000000141C7909C
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140099C40();   // 0x0000000140099C40
int sub_00000001407B2D20(void* pSetting);   // 0x00000001407B2D20
// iblis: differs the setting's value comes back in eax from the last call inside
void sub_000000014012E0B0();   // 0x000000014012E0B0
void sub_000000014012F2B0(int nMode);   // 0x000000014012F2B0
void sub_000000014012EB10();   // 0x000000014012EB10
struct Loader_14012EE30
{
    bool& bOwnFolder;                       // 0x00
    const char*& szPlayer;                  // 0x08
    bool& bChanged;                         // 0x10
    int& nMode;                             // 0x18
    bool sub_000000014012F0F0(Target_140080350* pContents);   // 0x000000014012F0F0
};
// Runs the loader on the file's contents while it is locked.
static __forceinline bool Run(File_14012EE30& tFile, Loader_14012EE30 tLoader)
{
    sub_0000000140080280(&tFile, tFile);
    const bool bResult = tLoader.sub_000000014012F0F0(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
    return bResult;
}
static __forceinline Store_14012EE30* GetStore() { return static_cast<Store_14012EE30*>(sub_0000000140759B70()); }

// A fixed key of the controller panel.
struct FixedKey_14012EE30
{
    unsigned action;                        // 0x00
    unsigned short key;                     // 0x04
    unsigned mode;                          // 0x08
};
extern FixedKey_14012EE30 g_00000001419E7DC0[15];   // 0x00000001419E7DC0
extern Binding g_00000001418F87D0[138];   // 0x00000001418F87D0
extern bool g_0000000141DEBB1F;   // 0x0000000141DEBB1F
extern unsigned g_0000000141DEBB28;   // 0x0000000141DEBB28
struct Callback_1404B9870
{
    int nId;                                // 0x00
    bool (*pfnCallback)();                  // 0x08
};
extern Callback_1404B9870 g_00000001418F8790[4];   // 0x00000001418F8790
extern Callback_1404B9870 g_0000000141955C40[4];   // 0x0000000141955C40
extern Callback_1404B9870 g_0000000141955C80[13];   // 0x0000000141955C80
void sub_000000014007AA80(int nId, bool (*pfnCallback)());   // 0x000000014007AA80
void sub_00000001405E66A0();   // 0x00000001405E66A0
void sub_00000001404B9870();   // 0x00000001404B9870
void sub_000000014007AC20(const void* pTable, int nCount, int nFlags);   // 0x000000014007AC20
bool sub_0000000140131090(unsigned action, unsigned mode);   // 0x0000000140131090
struct Action_14012EE30
{
    char unk0x00[0x12];
    bool bBound;                            // 0x12
    char unk0x13[0x18 - 0x13];
};
extern Action_14012EE30 g_00000001418A2300[0x45];   // 0x00000001418A2300

// Sets up the player's keys: reads the ones from the settings folder and then the player's own file, writes them back
// when they changed, fills the fixed table, registers the key callbacks once and marks which actions have a key.
// 0x000000014012EE30
void sub_000000014012EE30()
{
    {
        const int nPlayer = g_PlayerIndex;
        Store_14012EE30* pStore = GetStore();
        File_14012EE30 tFile = pStore->sub_000000014075ABC0(nPlayer, "Settings");
        sub_0000000140080280(&tFile, tFile);
        SharedBuffer_14012E2D0* pBuffer = sub_0000000140758E30(tFile.pContents, "Custom.key", false);
        sub_000000014012E2D0(pBuffer, reinterpret_cast<D2UnknownStrc*>(g_00000001418F9F30), reinterpret_cast<const D2UnknownStrc*>(g_00000001418F93D0));
        LeaveCriticalSection(tFile.pSection);
    }
    bool bOwnFolder = g_0000000141C7909C == 0;
    const unsigned int nPlayer = g_PlayerIndex;
    bool bChanged = false;
    const char* szPlayer = g_0000000141D22240[nPlayer].szName;
    int nMode = sub_00000001407B2D20(sub_0000000140099C40());
    File_14012EE30 tFile = GetStore()->sub_000000014075ABC0(nPlayer, bOwnFolder ? szPlayer : "Settings");
    if (Run(tFile, Loader_14012EE30{ bOwnFolder, szPlayer, bChanged, nMode }))
    {
        sub_000000014012E0B0();
        if (bChanged)
            sub_000000014012EB10();
    }
    else
    {
        sub_000000014012F2B0(nMode);
        sub_000000014012EB10();
    }
    memset(g_00000001418F87D0, 0, sizeof(g_00000001418F87D0));
    Binding* pBinding = g_00000001418F87D0;
    const FixedKey_14012EE30* pFixed = g_00000001419E7DC0;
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
    g_0000000141DEBB28 = 1;
    if (!g_0000000141DEBB1F)
    {
        g_0000000141DEBB1F = true;
        const Callback_1404B9870* pCallback = g_00000001418F8790;
        unsigned long long nLeft = 4;
        while (nLeft--)
        {
            sub_000000014007AA80(pCallback->nId, pCallback->pfnCallback);
            ++pCallback;
        }
        sub_00000001405E66A0();
        sub_00000001404B9870();
        sub_000000014007AC20(g_0000000141955C80, 13, 2);
        sub_000000014007AC20(g_0000000141955C40, 4, 2);
    }
    for (unsigned int i = 0; i < 0x45; ++i)
        g_00000001418A2300[i].bBound = sub_0000000140131090(i, 1) || sub_0000000140131090(i, 0);
}

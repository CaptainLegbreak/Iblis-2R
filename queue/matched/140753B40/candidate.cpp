struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ISteamUser_140753B40
{
    virtual void Slot0();
    virtual bool IsLoggedOn();
};
struct ISteamUtils_140753B40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual unsigned int GetAppId();
};
struct ISteam_140748070
{
    virtual void RequestCurrentStats();
};
struct Context_140748070
{
    ISteam_140748070* pInterface;
};
struct Context_1401203D0
{
    ISteamUser_140753B40* pInterface;
};
struct SteamContext_140617630
{
    ISteamUtils_140753B40* pInterface;
};
struct sub_0000000140746EF0_Client
{
    char unk0x00[0x60];
    void (*pRegister)(void* pCallback, int nCallback);               // +0x60
    char unk0x68[0x18];
    void* (*pRelease)(void* pContextData);                           // +0x80
};
// iblis: differs the +0x80 entry returns the initialised context here
typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
extern char g_0000000141C43D40[];   // 0x0000000141C43D40
extern SteamContext_140617630 g_0000000141C43D50;   // 0x0000000141C43D50
extern char g_0000000141C43D58[];   // 0x0000000141C43D58
extern Context_140748070 g_0000000141C43D68;   // 0x0000000141C43D68

template<class T> inline T* GetContextOf(sub_0000000140746EF0_Client* pClient, char* pData, T* pDefault)
{
    if (pClient)
    {
        void* (*pInit)(void* pContextData) = pClient->pRelease;
        return static_cast<T*>(pInit(pData));
    }
    return pDefault;
}
template<class T> inline T* GetContext(char* pData, T* pDefault) { return GetContextOf(g_0000000141E51BB0, pData, pDefault); }
inline ISteamUser_140753B40* SteamUser() { return GetContext(g_000000014189CDE8, &g_000000014189CDF8)->pInterface; }
inline ISteam_140748070* SteamUserStats() { return GetContext(g_0000000141C43D58, &g_0000000141C43D68)->pInterface; }

struct Settings_140748070;
struct Received_140753B40;
void sub_0000000140748060(Settings_140748070* pSettings, Received_140753B40* pReceived);   // 0x0000000140748060
// iblis: differs the settings and the answer, by their types here
extern const char g_00000001416668E0[];   // 0x00000001416668E0

struct Callback_140753B40
{
    const void* pVtbl;                      // 0x00
    unsigned char nFlags;                   // 0x08
    int nCallback;                          // 0x0C
    Settings_140748070* pOwner;             // 0x10
    void (*pfnRun)(Settings_140748070* pSettings, Received_140753B40* pReceived);   // 0x18

    __forceinline Callback_140753B40(Settings_140748070* p, void (*pfn)(Settings_140748070* pSettings, Received_140753B40* pReceived), sub_0000000140746EF0_Client*& pAfter)
    {
        pVtbl = g_00000001416668E0;
        pfnRun = pfn;
        sub_0000000140746EF0_Client* pClient = g_0000000141E51BB0;
        nFlags = 0;
        nCallback = 0;
        pOwner = p;
        if (pClient)
        {
            pClient->pRegister(this, 0x44D);
            pClient = g_0000000141E51BB0;
        }
        pAfter = pClient;
    }
};
// The player's achievements at Steam: they can be told once the player's stats have come.
struct Settings_140748070
{
    unsigned long long nAppId;              // 0x00
    bool bEnabled;                          // 0x08
    Callback_140753B40 tReceived;           // 0x10

    __forceinline explicit Settings_140748070(sub_0000000140746EF0_Client* pClient = nullptr) : nAppId(0), bEnabled(false), tReceived(this, sub_0000000140748060, pClient)
    {
        nAppId = GetContextOf(pClient, g_0000000141C43D40, &g_0000000141C43D50)->pInterface->GetAppId();
        if (SteamUserStats() && SteamUser() && SteamUser()->IsLoggedOn())
            SteamUserStats()->RequestCurrentStats();
    }
};
struct Object_1407487C0;
struct Deleter_1407487C0
{
    void operator()(Object_1407487C0* pObject) const;   // 0x00000001407487C0
};
extern Settings_140748070* g_0000000141D3A9F8;   // 0x0000000141D3A9F8

inline void* operator new(unsigned long long, void* p) { return p; }

// Starts the achievements once Steam knows the player.
// 0x0000000140753B40
bool sub_0000000140753B40()
{
    if (SteamUser())
    {
        void* const pMemory = GetAllocator()->Allocate(sizeof(Settings_140748070), 0x10);
        Settings_140748070* const pNew = pMemory ? new (pMemory) Settings_140748070() : nullptr;
        Settings_140748070* const pOld = g_0000000141D3A9F8;
        g_0000000141D3A9F8 = pNew;
        if (pOld)
            Deleter_1407487C0()(reinterpret_cast<Object_1407487C0*>(pOld));
    }
    return true;
}

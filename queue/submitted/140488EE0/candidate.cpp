#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_0000000140077380() {}
    StringView_0000000140077380(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
// noalias (non-original): the link knew that this lookup keeps no pointer to its key
__declspec(noalias) const char* StrGetStringByKey(const StringView_0000000140077380& tName);   // 0x0000000140477D70

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                             // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                            // 0x10
    bool bFlag;                            // 0x18

    MessageOptions_140CC7CC0() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            reinterpret_cast<Heap*>(&g_0000000141998D18)->free(pBuffer);
    }
};
// noalias (non-original): the link knew that the message box keeps no pointer to the options it takes over
__declspec(noalias) void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}
struct Event_140488EE0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140488EE0* pMessage);
};
// static (non-original): link-time code generation knew that no pointer reaches these globals. The setters at the end of
// the file only keep the compiler from taking them for constants.
static UI* g_0000000141E076A8;   // 0x0000000141E076A8
__forceinline void Post_140488EE0(Event_140488EE0& tEvent)
{
    if (g_0000000141E076A8)
    {
        g_0000000141E076A8->Send(&tEvent);
        if (tEvent.pData)
            reinterpret_cast<Heap*>(&g_0000000141998D18)->free(tEvent.pData);
    }
}
static int g_0000000141C78129;   // 0x0000000141C78129
static int g_0000000141C814A0;   // 0x0000000141C814A0
static bool g_0000000141E076DB;   // 0x0000000141E076DB
static bool g_0000000141DEBB2F;   // 0x0000000141DEBB2F
static int g_0000000141DD2390;   // 0x0000000141DD2390
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Session_140488EE0
{
    char pad00[0x515F49];
    bool bJoinSessionPending;                          // 0x515F49
};

struct JoinResult_140488EE0
{
    char pad00[8];
    bool bSucceeded;                        // 0x08
    char pad09[7];
    const char* pszError;                   // 0x10
};

// A game join finished: on success switches the front end to the game and unloads every panel; on failure shows
// the error text with an OK button.
// 0x0000000140488EE0
void sub_0000000140488EE0(const JoinResult_140488EE0* pResult)
{
    if (pResult->bSucceeded)
    {
        Session_140488EE0* pSession = reinterpret_cast<Session_140488EE0*>(sub_0000000140B8B7B0());
        pSession->bJoinSessionPending = false;
        g_0000000141C814A0 = 1;
        g_0000000141E076DB = true;
        g_0000000141DEBB2F = true;
        g_0000000141C78129 = 2;
        g_0000000141DD2390 = 0;
        auto nGoTarget = sub_000000014005FAB0("rontEndNavigation", 0xaf63fb4c86022139ull);
        auto nGoAction = sub_000000014005FAB0("oGame", 0xaf64094c86023903ull);
        Event_140488EE0 tGo;
        tGo.pData = nullptr;
        tGo.bFlag = true;
        tGo.nManager = nGoTarget;
        tGo.nEvent = nGoAction;
        Post_140488EE0(tGo);
        UI* pUI = g_0000000141E076A8;
        auto nUnloadTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        auto nUnloadAction = sub_000000014005FAB0("nloadAll", 0xaf64084c86023750ull);
        Event_140488EE0 tUnload;
        tUnload.pData = nullptr;
        tUnload.bFlag = true;
        tUnload.nManager = nUnloadTarget;
        tUnload.nEvent = nUnloadAction;
        if (pUI)
        {
            pUI->Send(&tUnload);
            if (tUnload.pData)
                reinterpret_cast<Heap*>(&g_0000000141998D18)->free(tUnload.pData);
        }
    }
    else
    {
        MessageOptions_140CC7CC0 tCallback;
        StringView_0000000140077380 tKey("strOk", 5);
        const char* szButton = StrGetStringByKey(tKey);
        sub_00000001405E6BF0(pResult->pszError, const_cast<char*>(szButton), &tCallback);
    }
}

void SetOnly_g_0000000141DD2390(int value) { g_0000000141DD2390 = value; }
void SetOnly_g_0000000141DEBB2F(bool value) { g_0000000141DEBB2F = value; }
void SetOnly_g_0000000141E076DB(bool value) { g_0000000141E076DB = value; }
void SetOnly_g_0000000141C814A0(int value) { g_0000000141C814A0 = value; }
void SetOnly_g_0000000141C78129(int value) { g_0000000141C78129 = value; }
void SetOnly_g_0000000141E076A8(UI* value) { g_0000000141E076A8 = value; }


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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140D4BA40
{
    unsigned long long n00;                             // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                            // 0x10
    bool bFlag;                            // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141A87F18))->free(pBuffer);
    }
};
void sub_0000000140656520(const char* pszText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}
struct Event_1404DFCD0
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
    virtual void Send(Event_1404DFCD0* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
__forceinline void Post_1404DFCD0(Event_1404DFCD0& tEvent)
{
    if (g_0000000141EF6910)
    {
        g_0000000141EF6910->Send(&tEvent);
        if (tEvent.pData)
            ((Heap*)((char*)&g_0000000141A87F18))->free(tEvent.pData);
    }
}
extern int g_0000000141D67339;   // 0x0000000141D67339
extern int g_0000000141D706AC;   // 0x0000000141D706AC
extern bool g_0000000141EF6943;   // 0x0000000141EF6943
extern bool g_0000000141EDADCF;   // 0x0000000141EDADCF
extern int g_0000000141EC1668;   // 0x0000000141EC1668

struct Lobby_1404DFCD0
{
    char pad0000[0x10F9];
    bool bJoining;                          // 0x10F9
};

struct JoinResult_1404DFCD0
{
    char pad00[8];
    bool bSucceeded;                        // 0x08
    char pad09[7];
    const char* pszError;                   // 0x10
    char pad18[0x38 - 0x18];
    Lobby_1404DFCD0* pLobby;                // 0x38
};

// A game join finished: on success switches the front end to the game and unloads every panel; on failure shows
// the error text with an OK button.
// 0x00000001404DFCD0
void sub_00000001404DFCD0(const JoinResult_1404DFCD0* pResult)
{
    if (pResult->bSucceeded)
    {
        g_0000000141D67339 = 2;
        g_0000000141D706AC = 1;
        g_0000000141EDADCF = true;
        g_0000000141EF6943 = true;
        g_0000000141EC1668 = 0;
        auto nGoTarget = sub_00000001400649B0("rontEndNavigation", 0xaf63fb4c86022139ull);
        auto nGoAction = sub_00000001400649B0("oGame", 0xaf64094c86023903ull);
        Event_1404DFCD0 tGo;
        tGo.pData = nullptr;
        tGo.bFlag = true;
        tGo.nManager = nGoTarget;
        tGo.nEvent = nGoAction;
        Post_1404DFCD0(tGo);
        UI* pUI = g_0000000141EF6910;
        auto nUnloadTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        auto nUnloadAction = sub_00000001400649B0("nloadAll", 0xaf64084c86023750ull);
        Event_1404DFCD0 tUnload;
        tUnload.pData = nullptr;
        tUnload.bFlag = true;
        tUnload.nManager = nUnloadTarget;
        tUnload.nEvent = nUnloadAction;
        if (pUI)
        {
            pUI->Send(&tUnload);
            if (tUnload.pData)
                ((Heap*)((char*)&g_0000000141A87F18))->free(tUnload.pData);
        }
    }
    else
    {
        {
            MessageOptions_140D4BA40 tCallback;
            StringView_1401EB9D0 tKey("strOk", 5);
            void* pButton = sub_00000001404C3C50(&tKey);
            sub_0000000140656520(pResult->pszError, pButton, &tCallback);
        }
        pResult->pLobby->bJoining = false;
    }
}

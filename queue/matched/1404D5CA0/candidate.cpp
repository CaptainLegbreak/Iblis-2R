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
struct Event_1404D5CA0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};
struct Manager_1404D5CA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1404D5CA0* pMessage);
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
inline void Send(Event_1404D5CA0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1404D5CA0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        ((Heap*)((char*)&g_0000000141A87F18))->free(pMessage->pData);
}
__forceinline void UpdateCharacterInfo_1404D5CA0()
{
    auto nAction = HashName("UpdateCharacterInfo");
    auto nTarget = HashName("MainMenuHD");
    Event_1404D5CA0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    Send(&tEvent);
}
extern int g_0000000141D706B0;   // 0x0000000141D706B0
void sub_00000001404D2980();   // 0x00000001404D2980

struct Result_1404D5CA0
{
    int nState;                             // 0x00
    bool bRetry;                            // 0x04
    bool bShowError;                        // 0x05
    bool bSucceeded;                        // 0x06
};

// The online character list request finished: on success, or on a first failure, refreshes the main menu's
// character info (showing "can't connect" when asked); a failure that should retry starts the request again.
// 0x00000001404D5CA0
void sub_00000001404D5CA0(void* pThis, const Result_1404D5CA0* pResult)
{
    if (!pResult->bSucceeded)
    {
        if (pResult->nState != 1)
            return;
        if (pResult->bRetry)
        {
            sub_00000001404D2980();
            return;
        }
        g_0000000141D706B0 = 0;
        UpdateCharacterInfo_1404D5CA0();
        if (pResult->bShowError)
        {
            MessageOptions_140D4BA40 tCallback;
            StringView_1401EB9D0 tKey("strOk", 5);
            void* pButton = sub_00000001404C3C50(&tKey);
            tKey = StringView_1401EB9D0("strcantconnectserver", 0x14);
            void* pText = sub_00000001404C3C50(&tKey);
            sub_0000000140656520((const char*)pText, pButton, &tCallback);
        }
    }
    else
    {
        g_0000000141D706B0 = 0;
        UpdateCharacterInfo_1404D5CA0();
    }
}

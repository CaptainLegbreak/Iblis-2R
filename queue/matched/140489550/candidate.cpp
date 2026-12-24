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

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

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
            ((Heap*)((char*)&g_0000000141998D18))->free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}
struct Event_140489550
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};
struct Manager_140489550
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140489550* pMessage);
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
inline void Send(Event_140489550* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140489550*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        ((Heap*)((char*)&g_0000000141998D18))->free(pMessage->pData);
}
__forceinline void UpdateCharacterInfo_140489550()
{
    auto nAction = HashName("UpdateCharacterInfo");
    auto nTarget = HashName("MainMenuHD");
    Event_140489550 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    Send(&tEvent);
}
extern int g_0000000141C814A4;   // 0x0000000141C814A4
void sub_0000000140486280();   // 0x0000000140486280

struct Result_140489550
{
    int nState;                             // 0x00
    bool bRetry;                            // 0x04
    bool bShowError;                        // 0x05
    bool bSucceeded;                        // 0x06
};

// The online character list request finished: on success, or on a first failure, refreshes the main menu's
// character info (showing "can't connect" when asked); a failure that should retry starts the request again.
// 0x0000000140489550
void sub_0000000140489550(void* pThis, const Result_140489550* pResult)
{
    if (!pResult->bSucceeded)
    {
        if (pResult->nState != 1)
            return;
        if (pResult->bRetry)
        {
            sub_0000000140486280();
            return;
        }
        g_0000000141C814A4 = 0;
        UpdateCharacterInfo_140489550();
        if (pResult->bShowError)
        {
            MessageOptions_140CC7CC0 tCallback;
            StringView_1401A9400 tKey("strOk", 5);
            void* pButton = sub_0000000140477D70(&tKey);
            tKey = StringView_1401A9400("strcantconnectserver", 0x14);
            void* pText = sub_0000000140477D70(&tKey);
            sub_00000001405E6BF0((const char*)pText, pButton, &tCallback);
        }
    }
    else
    {
        g_0000000141C814A4 = 0;
        UpdateCharacterInfo_140489550();
    }
}

#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1405E6920
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1405E6920
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1405E6920* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_1405E6920* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1405E6920*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51
};
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140
struct TimedPanel;
Widget* sub_00000001405E7D00();   // 0x00000001405E7D00
bool sub_0000000140622AD0(TimedPanel* panel);   // 0x0000000140622AD0

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0 { void* aWords[5]; };
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct Callable_1405E6920
{
    virtual void Destroy(bool bFree);
    virtual void Invoke();
};
// A callable: inline storage, or a tagged heap pointer in its first word.
struct Callback_140486F20 : Storage_14006E5A0
{
    Callback_140486F20(const Callback_140486F20& t)
    {
        aWords[0] = reinterpret_cast<void*>(1);
        sub_000000014006E5A0(this, const_cast<Callback_140486F20*>(&t));
    }
    Callable_1405E6920* Get()
    {
        unsigned long long nWord = reinterpret_cast<unsigned long long>(aWords[0]);
        return (nWord & 1) ? reinterpret_cast<Callable_1405E6920*>(nWord & ~1ull) : reinterpret_cast<Callable_1405E6920*>(this);
    }
    void operator()()
    {
        Callable_1405E6920* p = reinterpret_cast<Tagged14005F1C0*>(this)->bHeap
            ? reinterpret_cast<Callable_1405E6920*>(reinterpret_cast<unsigned long long>(aWords[0]) & ~1ull)
            : reinterpret_cast<Callable_1405E6920*>(this);
        p->Invoke();
    }
    ~Callback_140486F20()
    {
        Callable_1405E6920* p = reinterpret_cast<Tagged14005F1C0*>(this)->bHeap
            ? reinterpret_cast<Callable_1405E6920*>(reinterpret_cast<unsigned long long>(aWords[0]) & ~1ull)
            : reinterpret_cast<Callable_1405E6920*>(this);
        if (p)
        {
            p->Destroy(false);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Owner_1405E39A0;
void sub_00000001405E39A0(Owner_1405E39A0* pThis, Callback_140486F20 tFrom);   // 0x00000001405E39A0
// iblis: differs the slot is the callback, passed by value

__forceinline void ClosePanel_1405E6920(const char* pName, unsigned long long nSize)
{
    auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
    auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Event_1405E6920 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), pName, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Runs the callback once the licence or account linking modal is closed (closing the one that is up), or, when a
// timed blocking panel is still busy, hands the callback to it; otherwise closes the blocking panel and runs it.
// 0x00000001405E6920
void sub_00000001405E6920(Callback_140486F20 tCallback)
{
    Widget* pEula = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, "EULAModal") : nullptr;
    Widget* pLinking = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, "AccountLinkingModal") : nullptr;
    if (pEula && pEula->visible)
    {
        ClosePanel_1405E6920("EULAModal", sizeof("EULAModal"));
        tCallback();
    }
    else if (pLinking && pLinking->visible)
    {
        ClosePanel_1405E6920("AccountLinkingModal", sizeof("AccountLinkingModal"));
        tCallback();
    }
    else
    {
        Widget* pBlocking = sub_00000001405E7D00();
        if (pBlocking && !sub_0000000140622AD0((TimedPanel*)pBlocking))
        {
            sub_00000001405E39A0((Owner_1405E39A0*)pBlocking, tCallback);
        }
        else
        {
            ClosePanel_1405E6920("BlockingPanel", sizeof("BlockingPanel"));
            tCallback();
        }
    }
}

#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140656250
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140656250
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140656250* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140656250* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140656250*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51
};
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60
struct TimedPanel;
Widget* sub_0000000140657640();   // 0x0000000140657640
bool sub_0000000140692660(TimedPanel* panel);   // 0x0000000140692660

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0 { void* aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Callable_140656250
{
    virtual void Destroy(bool bFree);
    virtual void Invoke();
};
// A callable: inline storage, or a tagged heap pointer in its first word.
struct Callback_140656250 : Storage_1400781C0
{
    Callback_140656250(const Callback_140656250& t)
    {
        aWords[0] = reinterpret_cast<void*>(1);
        sub_00000001400781C0(this, const_cast<Callback_140656250*>(&t));
    }
    Callable_140656250* Get()
    {
        unsigned long long nWord = reinterpret_cast<unsigned long long>(aWords[0]);
        return (nWord & 1) ? reinterpret_cast<Callable_140656250*>(nWord & ~1ull) : reinterpret_cast<Callable_140656250*>(this);
    }
    void operator()()
    {
        Callable_140656250* p = reinterpret_cast<Tagged14005F1C0*>(this)->bHeap
            ? reinterpret_cast<Callable_140656250*>(reinterpret_cast<unsigned long long>(aWords[0]) & ~1ull)
            : reinterpret_cast<Callable_140656250*>(this);
        p->Invoke();
    }
    ~Callback_140656250()
    {
        Callable_140656250* p = reinterpret_cast<Tagged14005F1C0*>(this)->bHeap
            ? reinterpret_cast<Callable_140656250*>(reinterpret_cast<unsigned long long>(aWords[0]) & ~1ull)
            : reinterpret_cast<Callable_140656250*>(this);
        if (p)
        {
            p->Destroy(false);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Owner_140653270;
void sub_0000000140653270(Owner_140653270* pThis, Callback_140656250 tFrom);   // 0x0000000140653270
// iblis: differs the slot is the callback, passed by value

__forceinline void ClosePanel_140656250(const char* pName, unsigned long long nSize)
{
    auto nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
    auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Event_140656250 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), pName, nSize);
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Runs the callback once the licence or account linking modal is closed (closing the one that is up), or, when a
// timed blocking panel is still busy, hands the callback to it; otherwise closes the blocking panel and runs it.
// 0x0000000140656250
void sub_0000000140656250(Callback_140656250 tCallback)
{
    Widget* pEula = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, "EULAModal") : nullptr;
    Widget* pLinking = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, "AccountLinkingModal") : nullptr;
    if (pEula && pEula->visible)
    {
        ClosePanel_140656250("EULAModal", sizeof("EULAModal"));
        tCallback();
    }
    else if (pLinking && pLinking->visible)
    {
        ClosePanel_140656250("AccountLinkingModal", sizeof("AccountLinkingModal"));
        tCallback();
    }
    else
    {
        Widget* pBlocking = sub_0000000140657640();
        if (pBlocking && !sub_0000000140692660((TimedPanel*)pBlocking))
        {
            sub_0000000140653270((Owner_140653270*)pBlocking, tCallback);
        }
        else
        {
            ClosePanel_140656250("BlockingPanel", sizeof("BlockingPanel"));
            tCallback();
        }
    }
}

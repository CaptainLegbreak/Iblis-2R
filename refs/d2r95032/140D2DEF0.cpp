extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_140D2DEF0
{
    unsigned long long nAction;     // 0x00
    unsigned long long nTarget;     // 0x08
    void* pData;                    // 0x10
    bool bFlag;                     // 0x18
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_140D2DEF0* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_140D2DEF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1406577E0)
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_140D2DEF0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};

template <class T>
struct Shared_140D2DEF0
{
    T* pObject;                                 // 0x00
    RefCount_140D2DEF0* pRefCount;                     // 0x08

    ~Shared_140D2DEF0()
    {
        RefCount_140D2DEF0* const pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Widget;
void sub_0000000140D2E320(Widget* pPanel, int nTab);   // 0x0000000140D2E320

struct Panel_140D2DEF0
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
    virtual void Slot9();
    virtual void Slot10();
    virtual unsigned long long GetId();         // slot 11
};

struct Event_140D2DEF0
{
    void* p00;                                  // 0x00
    unsigned long long nPanel;                  // 0x08
    int nTab;                                   // 0x10
    const char* pszSubPanel;                    // 0x18
    char unk0x20[0x20];
    bool bOpen;                                 // 0x40
};

inline void Send_140D2DEF0(const char* pszTarget, const char* pszAction, const Event_140D2DEF0* pEvent)
{
    Message_140D2DEF0 tMessage;
    unsigned long long nTarget = HashName(pszTarget);
    unsigned long long nAction = HashName(pszAction);
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    const char* pszText = pEvent->pszSubPanel;
    if (pszText)
    {
        sub_00000001406577E0((Buffer_1406577E0*)&tMessage, pszText, strlen(pszText) + 1);
        tMessage.bFlag = true;
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_140D2DEF0*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
}

// Answers a lobby event meant for this panel: selects the event's tab and, when it asks for one, opens the play sub panel.
// 0x0000000140D2DEF0
void sub_0000000140D2DEF0(Panel_140D2DEF0* pPanel, Shared_140D2DEF0<Event_140D2DEF0> tEvent)
{
    if (pPanel)
    {
        const Event_140D2DEF0* pEvent = tEvent.pObject;
        if (pEvent && pPanel->GetId() == pEvent->nPanel)
        {
            sub_0000000140D2E320(reinterpret_cast<Widget*>(pPanel), pEvent->nTab);
            if (pEvent->bOpen)
                Send_140D2DEF0("OpenPlaySubPanel", "ConsoleLobby", pEvent);
        }
    }
}

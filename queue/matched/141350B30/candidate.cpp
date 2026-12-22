extern "C" long _InterlockedExchangeAdd(long volatile* pnValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Client_141356120;
void sub_0000000141356120(Client_141356120* pClient);   // 0x0000000141356120

struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct RefCount_141350B30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct Closable_141350B30
{
    virtual void Slot0();
    virtual void Close();
};

struct ClosableRef_141350B30
{
    Closable_141350B30* pObject;                // 0x00
    RefCount_141350B30* pRep;                   // 0x08

    void Close()
    {
        ClosableRef_141350B30* const& pThis = this;   // non-original: keeps the member's address in a register
        if (pThis->pObject)
            pThis->pObject->Close();
        sub_00000001404D4910((SharedPtr_1404D4910*)pThis);
    }
};

struct Session_141350B30
{
    char pad00[0xB0];
    ClosableRef_141350B30 tSocket;              // 0xB0
};

struct SessionRef_141350B30
{
    Session_141350B30* pObject;                 // 0x00
    RefCount_141350B30* pRep;                   // 0x08

    void Reset()
    {
        pObject = nullptr;
        RefCount_141350B30* pOld = pRep;
        pRep = nullptr;
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Scheduler_141350B30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};

struct Held_141350B30
{
    virtual void Destroy(unsigned int nFlags);
};

struct Function_141350B30
{
    Tagged14005F1C0 tTagged;                    // 0x00
    char aInline[0x20];                         // 0x08

    void Reset()
    {
        Held_141350B30* pHeld = tTagged.bHeap ? (Held_141350B30*)(tTagged.nValue & ~1ull) : (Held_141350B30*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Client_141350B30
{
    char pad000[0x180];
    ClosableRef_141350B30 tResolver;            // 0x180
    char pad190[0x8];
    Scheduler_141350B30* pScheduler;            // 0x198
    char pad1A0[0x40];
    bool bConnected;                            // 0x1E0
    SessionRef_141350B30 tSession;              // 0x1E8
    char pad1F8[0xA8];
    Function_141350B30 tOnClosed;               // 0x2A0
    char pad2C8[0x10];
    unsigned long long nTimer;                  // 0x2D8

    void Shutdown();
};

// Fails the pending requests, closes the session, cancels the timer and drops what the connection held.
// 0x0000000141350B30
void Client_141350B30::Shutdown()
{
    sub_0000000141356120((Client_141356120*)this);
    if (tSession.pObject)
        tSession.pObject->tSocket.Close();
    pScheduler->Cancel(nTimer);
    nTimer = 0;
    tSession.Reset();
    sub_00000001404D4910((SharedPtr_1404D4910*)&tResolver);
    bConnected = false;
    tOnClosed.Reset();
}

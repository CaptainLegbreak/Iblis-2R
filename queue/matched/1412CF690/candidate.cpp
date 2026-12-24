extern "C" long _InterlockedExchangeAdd(long volatile* pnValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Client_1412CAA80;
void sub_00000001412CAA80(Client_1412CAA80* pClient);   // 0x00000001412CAA80

struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct RefCount_1412CF690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

struct Closable_1412CF690
{
    virtual void Slot0();
    virtual void Close();
};

struct ClosableRef_1412CF690
{
    Closable_1412CF690* pObject;                // 0x00
    RefCount_1412CF690* pRep;                   // 0x08

    void Close()
    {
        ClosableRef_1412CF690* const& pThis = this;   // non-original: keeps the member's address in a register
        if (pThis->pObject)
            pThis->pObject->Close();
        sub_00000001404881F0((SharedPtr_1404881F0*)pThis);
    }
};

struct Session_1412CF690
{
    char pad00[0xB0];
    ClosableRef_1412CF690 tSocket;              // 0xB0
};

struct SessionRef_1412CF690
{
    Session_1412CF690* pObject;                 // 0x00
    RefCount_1412CF690* pRep;                   // 0x08

    void Reset()
    {
        pObject = nullptr;
        RefCount_1412CF690* pOld = pRep;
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

struct Scheduler_1412CF690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};

struct Held_1412CF690
{
    virtual void Destroy(unsigned int nFlags);
};

struct Function_1412CF690
{
    Tagged14005F1C0 tTagged;                    // 0x00
    char aInline[0x20];                         // 0x08

    void Reset()
    {
        Held_1412CF690* pHeld = tTagged.bHeap ? (Held_1412CF690*)(tTagged.nValue & ~1ull) : (Held_1412CF690*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Client_1412CF690
{
    char pad000[0x180];
    ClosableRef_1412CF690 tResolver;            // 0x180
    char pad190[0x8];
    Scheduler_1412CF690* pScheduler;            // 0x198
    char pad1A0[0x40];
    bool bConnected;                            // 0x1E0
    SessionRef_1412CF690 tSession;              // 0x1E8
    char pad1F8[0xA8];
    Function_1412CF690 tOnClosed;               // 0x2A0
    char pad2C8[0x10];
    unsigned long long nTimer;                  // 0x2D8

    void Shutdown();
};

// Fails the pending requests, closes the session, cancels the timer and drops what the connection held.
// 0x00000001412CF690
void Client_1412CF690::Shutdown()
{
    sub_00000001412CAA80((Client_1412CAA80*)this);
    if (tSession.pObject)
        tSession.pObject->tSocket.Close();
    pScheduler->Cancel(nTimer);
    nTimer = 0;
    tSession.Reset();
    sub_00000001404881F0((SharedPtr_1404881F0*)&tResolver);
    bConnected = false;
    tOnClosed.Reset();
}

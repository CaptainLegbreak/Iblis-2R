extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_141325740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A shared pointer: the object and its reference count.
struct Shared_141325740
{
    void* pObject;                  // 0x00
    RefCount_141325740* pRep;       // 0x08

    Shared_141325740() : pObject(0), pRep(0) {}
    ~Shared_141325740()
    {
        RefCount_141325740* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

// The event handed to the listener.
struct Event_141325740
{
    void* pKey;                     // 0x00
    void* pSource;                  // 0x08
    void* pData;                    // 0x10
    int nFlags;                     // 0x18
    Shared_141325740 tResult;       // 0x20

    explicit Event_141325740(void* pData_) : pData(pData_), nFlags(0) {}
};

struct IListener_141325740;

// The listener's table of entry points.
struct ListenerTable_141325740
{
    void* pSlot0;
    void* pSlot1;
    void (*pfnNotify)(IListener_141325740* pListener, Event_141325740* pEvent, void* pData);   // 0x10
};

struct IListener_141325740
{
    ListenerTable_141325740* pTable;   // 0x00
};

struct Sender_141325740
{
    void* pVtbl;                    // 0x00
    void* pSource;                  // 0x08
    IListener_141325740* pListener; // 0x10
};

// Builds an event from the key, the sender's source and the data, and hands it to the listener.
// 0x0000000141325740
void sub_0000000141325740(Sender_141325740* pThis, void** ppKey, void* pData)
{
    IListener_141325740* pListener = pThis->pListener;
    ListenerTable_141325740* pTable = pListener->pTable;
    Event_141325740 tEvent(pData);
    void (*pfnNotify)(IListener_141325740*, Event_141325740*, void*) = pTable->pfnNotify;
    tEvent.pKey = *ppKey;
    tEvent.pSource = pThis->pSource;
    pfnNotify(pListener, &tEvent, pData);
}

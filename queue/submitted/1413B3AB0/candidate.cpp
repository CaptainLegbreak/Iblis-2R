extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1413B3AB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A shared pointer: the object and its reference count.
struct Shared_1413B3AB0
{
    void* pObject;                  // 0x00
    RefCount_1413B3AB0* pRep;       // 0x08

    Shared_1413B3AB0() : pObject(0), pRep(0) {}
    ~Shared_1413B3AB0()
    {
        RefCount_1413B3AB0* pCount = pRep;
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
struct Event_1413B3AB0
{
    void* pKey;                     // 0x00
    void* pSource;                  // 0x08
    void* pData;                    // 0x10
    int nFlags;                     // 0x18
    Shared_1413B3AB0 tResult;       // 0x20

    explicit Event_1413B3AB0(void* pData_) : pData(pData_), nFlags(0) {}
};

struct IListener_1413B3AB0;

// The listener's table of entry points.
struct ListenerTable_1413B3AB0
{
    void* pSlot0;
    void* pSlot1;
    void (*pfnNotify)(IListener_1413B3AB0* pListener, Event_1413B3AB0* pEvent, void* pData);   // 0x10
};

struct IListener_1413B3AB0
{
    ListenerTable_1413B3AB0* pTable;   // 0x00
};

struct Sender_1413B3AB0
{
    void* pVtbl;                    // 0x00
    void* pSource;                  // 0x08
    IListener_1413B3AB0* pListener; // 0x10
};

// Builds an event from the key, the sender's source and the data, and hands it to the listener.
// 0x00000001413B3AB0
void sub_00000001413B3AB0(Sender_1413B3AB0* pThis, void** ppKey, void* pData)
{
    IListener_1413B3AB0* pListener = pThis->pListener;
    ListenerTable_1413B3AB0* pTable = pListener->pTable;
    Event_1413B3AB0 tEvent(pData);
    void (*pfnNotify)(IListener_1413B3AB0*, Event_1413B3AB0*, void*) = pTable->pfnNotify;
    tEvent.pKey = *ppKey;
    tEvent.pSource = pThis->pSource;
    pfnNotify(pListener, &tEvent, pData);
}

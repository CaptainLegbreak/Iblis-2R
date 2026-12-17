struct Pages_1405339A0
{
    void* pUnknown00;               // 0x00
    unsigned int** ppFirst;         // 0x08
    unsigned int** ppLast;          // 0x10
};

struct Listener_1405339A0;
struct Dispatcher_1405339A0;
struct Event_1405339A0 {};

struct Invoker_1405339A0
{
    void (*pfnInvoke)(Listener_1405339A0* pListener, Dispatcher_1405339A0* pDispatcher, unsigned int* pEntity, Event_1405339A0* pEvent);
};

struct Listener_1405339A0
{
    void* aStorage[3];              // 0x00
    Invoker_1405339A0* pInvoker;    // 0x18
    Pages_1405339A0* pRegistry;     // 0x20
};

struct Dispatcher_1405339A0
{
    Listener_1405339A0* pBegin;     // 0x00
    Listener_1405339A0* pEnd;       // 0x08
};

inline bool IsValid_1405339A0(Pages_1405339A0* pRegistry, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pRegistry->ppLast - pRegistry->ppFirst))
    {
        unsigned int* pEntries = pRegistry->ppFirst[nPage];
        if (pEntries && (pEntries[nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return true;
    }
    return false;
}

// Calls every listener, last first, whose registry still holds the entity.
// 0x1405339A0
void sub_00000001405339A0(Dispatcher_1405339A0* pThis, unsigned int nEntity)
{
    struct
    {
        unsigned int nEntity;
        Event_1405339A0 tEvent;
    } tArgs;
    tArgs.nEntity = nEntity;
    for (long long n = pThis->pEnd - pThis->pBegin; n; --n)
    {
        Listener_1405339A0* pListener = &pThis->pBegin[n - 1];
        if (pListener->pRegistry && IsValid_1405339A0(pListener->pRegistry, nEntity))
        {
            pListener->pInvoker->pfnInvoke(pListener, pThis, &tArgs.nEntity, &tArgs.tEvent);
        }
    }
}

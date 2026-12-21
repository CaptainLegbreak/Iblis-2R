struct Storage_1400781C0
{
    unsigned long long aWords[5];

    Storage_1400781C0(Storage_1400781C0& other);
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

inline Storage_1400781C0::Storage_1400781C0(Storage_1400781C0& other)
{
    aWords[0] = 1;
    sub_00000001400781C0(this, &other);
}
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0

// The handler held in a listener's storage: slot 0 destroys it, slot 1 calls it with the event.
class Handler_1400780C0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};

// A listener: its handler, then a word kept with it.
struct Listener_1400780C0
{
    Storage_1400781C0 tHandler;             // 0x00
    unsigned long long n28;                 // 0x28

    Listener_1400780C0(Listener_1400780C0& other) : tHandler(other.tHandler), n28(other.n28)
    {
    }

    ~Listener_1400780C0()
    {
        Handler_1400780C0* pHandler = (*(const unsigned char*)&tHandler & 1)
            ? (Handler_1400780C0*)(tHandler.aWords[0] & ~1ULL) : (Handler_1400780C0*)&tHandler;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tHandler);
        }
    }

    Handler_1400780C0* Get()
    {
        return (*(const unsigned char*)&tHandler & 1)
            ? (Handler_1400780C0*)(tHandler.aWords[0] & ~1ULL) : (Handler_1400780C0*)&tHandler;
    }

    void operator()(const void* pEvent)
    {
        if (Get())
            Get()->Invoke(pEvent);
    }
};

struct ListenerList_1400780C0
{
    Listener_1400780C0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};

// When the registry's first byte (events enabled) is set, calls a copy of every listener in the list with the event.
// 0x00000001400780C0
void sub_00000001400780C0(char* pTarget, const void* pEvent)
{
    if (!*(const char*)sub_000000014028B4C0())
        return;
    ListenerList_1400780C0* pList = (ListenerList_1400780C0*)pTarget;
    for (Listener_1400780C0* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
    {
        Listener_1400780C0 tListener(*pListener);
        tListener(pEvent);
    }
}

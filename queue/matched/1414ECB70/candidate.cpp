// Waits for the stream to drain: marks the locked source as flushing, then, until the locked source is enabled, the
// stream reports it is done or the timeout (default 1000 ms) passes, pumps the stream when it has no handler and
// sleeps 10 ms at a time. Returns true when nothing is left (the reverse of the has-data check).
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Stream_1414ECAB0;
bool sub_00000001414ECAB0(Stream_1414ECAB0* pThis);   // 0x00000001414ECAB0

class Source_1414ECB70
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
};

struct LockedSource_1414ECB70
{
    char pad0[0x10];
    volatile bool bEnabled;                 // 0x10
    bool bFlushing;                         // 0x11
};

class Stream_1414ECB70
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Pump(long long* pTimeout);                 // slot 6
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual bool IsDone();                                  // slot 20

    bool Flush(unsigned int nTimeoutMs);

    char pad8[0x28 - 0x08];
    CRITICAL_SECTION tLock;                 // 0x28
    char pad50[0xB0 - 0x50];
    Source_1414ECB70* pSource;              // 0xB0
    char padB8[0xD0 - 0xB8];
    LockedSource_1414ECB70* pLockedSource;  // 0xD0
    char padD8[0x130 - 0xD8];
    void* pHandler;                         // 0x130
};

// 0x00000001414ECB70
bool Stream_1414ECB70::Flush(unsigned int nTimeoutMs)
{
    const unsigned int nTimeout = nTimeoutMs ? nTimeoutMs : 1000;
    EnterCriticalSection(&tLock);
    pLockedSource->bFlushing = true;
    LeaveCriticalSection(&tLock);
    unsigned int nWaited = 0;
    while (!pLockedSource->bEnabled && !IsDone() && nWaited < nTimeout)
    {
        if (!pHandler)
        {
            long long nPumpTimeout = 10000000;
            Pump(&nPumpTimeout);
            pSource->Update();
        }
        Sleep(10);
        nWaited += 10;
    }
    EnterCriticalSection(&tLock);
    pLockedSource->bFlushing = false;
    const bool bEmpty = !sub_00000001414ECAB0(reinterpret_cast<Stream_1414ECAB0*>(this));
    LeaveCriticalSection(&tLock);
    return bEmpty;
}

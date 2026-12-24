// iblis: std:c++17
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

extern void* g_000000014170B5B8[];   // 0x000000014170B5B8

struct ILock_1412ACE80
{
    virtual void Slot0();
    virtual void Lock(int nFlags);      // 0x08
    virtual void Unlock();              // 0x10
};

struct ErrorSink_1412ACE80
{
    virtual void Slot0();
    virtual void Report(unsigned long long nError, const char* szText);   // 0x08
    virtual void Clear();                                             // 0x10
};

// The callable the function object holds, inline or on the heap: slot 0 destroys it.
struct Callable_1412ACE80
{
    virtual void Destroy(unsigned int nFlags);
};

// A function object: the callable lives inline (its vtable pointer is the first word) or on the heap when the low
// bit of the first word is set.
struct Function_1412ACE80
{
    union
    {
        Tagged14005F1C0 tTagged;        // 0x00
        const void* pVtbl;
    };
    alignas(8) char aStorage[0x20];     // 0x08

    explicit Function_1412ACE80(void* pBound)
    {
        *(void**)aStorage = pBound;
        pVtbl = g_000000014170B5B8;
    }

    ~Function_1412ACE80()
    {
        Callable_1412ACE80* pHeld = tTagged.bHeap ? (Callable_1412ACE80*)(tTagged.nValue & ~1ull) : (Callable_1412ACE80*)this;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct LockGuard_1412ACE80
{
    ILock_1412ACE80* pLock;

    explicit LockGuard_1412ACE80(ILock_1412ACE80* pTarget) : pLock(pTarget) { pLock->Lock(0); }
    ~LockGuard_1412ACE80() { pLock->Unlock(); }
};

struct Config_1412ACE80
{
    char pad0x000[0x08];
    void* pSettings;                    // 0x08
    char pad0x010[0x120 - 0x10];
    bool bEnabled;                      // 0x120
};

struct Device_1412ACE80
{
    virtual bool IsReady();             // 0x00
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Start(void* pTarget, void* pSettings, Function_1412ACE80&& tOnDone);   // 0x28
};

struct Session_1412ACE80
{
    char pad0x00[0x10];
    ILock_1412ACE80* pLock;             // 0x10
    Device_1412ACE80* pDevice;          // 0x18
    Config_1412ACE80* pConfig;          // 0x20
    ErrorSink_1412ACE80 tErrors;        // 0x28
    char pad0x30[0x60 - 0x30];
    bool bStarted;                      // 0x60
    void* pTarget;                      // 0x68

    bool sub_00000001412ACE80();
};

// Starts the session once: reports error 10 when the device is not ready and 18 when the configuration is
// disabled; otherwise starts the device with a completion callback bound to this session.
// 0x00000001412ACE80
bool Session_1412ACE80::sub_00000001412ACE80()
{
    LockGuard_1412ACE80 tGuard(pLock);
    if (bStarted)
        return true;
    if (!pDevice->IsReady())
    {
        tErrors.Report(0x50000000Aull, "[INTERNAL] UPNP not supported");
        return false;
    }
    if (!pConfig->bEnabled)
    {
        tErrors.Report(0x500000012ull, "[INTERNAL] Local protocol not started");
        return false;
    }
    pDevice->Start(pTarget, pConfig->pSettings, Function_1412ACE80(this));
    bStarted = true;
    tErrors.Clear();
    return true;
}

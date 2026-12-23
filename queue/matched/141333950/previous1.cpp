// iblis: std:c++17
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern void* g_00000001417F8A78[];   // 0x00000001417F8A78

struct ILock_141333950
{
    virtual void Slot0();
    virtual void Lock(int nFlags);      // 0x08
    virtual void Unlock();              // 0x10
};

struct ErrorSink_141333950
{
    virtual void Slot0();
    virtual void Report(unsigned long long nError, const char* szText);   // 0x08
    virtual void Clear();                                             // 0x10
};

// The callable the function object holds, inline or on the heap: slot 0 destroys it.
struct Callable_141333950
{
    virtual void Destroy(unsigned int nFlags);
};

// A function object: the callable lives inline (its vtable pointer is the first word) or on the heap when the low
// bit of the first word is set.
struct Function_141333950
{
    union
    {
        Tagged14005F1C0 tTagged;        // 0x00
        const void* pVtbl;
    };
    alignas(8) char aStorage[0x20];     // 0x08

    explicit Function_141333950(void* pBound)
    {
        *(void**)aStorage = pBound;
        pVtbl = g_00000001417F8A78;
    }

    ~Function_141333950()
    {
        Callable_141333950* pHeld = tTagged.bHeap ? (Callable_141333950*)(tTagged.nValue & ~1ull) : (Callable_141333950*)this;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct LockGuard_141333950
{
    ILock_141333950* pLock;

    explicit LockGuard_141333950(ILock_141333950* pTarget) : pLock(pTarget) { pLock->Lock(0); }
    ~LockGuard_141333950() { pLock->Unlock(); }
};

struct Config_141333950
{
    char pad0x000[0x08];
    void* pSettings;                    // 0x08
    char pad0x010[0x118 - 0x10];
    bool bEnabled;                      // 0x118
};

struct Device_141333950
{
    virtual bool IsReady();             // 0x00
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Start(void* pTarget, void* pSettings, Function_141333950&& tOnDone);   // 0x28
};

struct Session_141333950
{
    char pad0x00[0x10];
    ILock_141333950* pLock;             // 0x10
    Device_141333950* pDevice;          // 0x18
    Config_141333950* pConfig;          // 0x20
    ErrorSink_141333950 tErrors;        // 0x28
    char pad0x30[0x58 - 0x30];
    bool bStarted;                      // 0x58
    void* pTarget;                      // 0x60

    bool sub_0000000141333950();
};

// Starts the session once: reports error 10 when the device is not ready and 18 when the configuration is
// disabled; otherwise starts the device with a completion callback bound to this session.
// 0x0000000141333950
bool Session_141333950::sub_0000000141333950()
{
    LockGuard_141333950 tGuard(pLock);
    if (bStarted)
        return true;
    if (!pDevice->IsReady())
    {
        tErrors.Report(0x50000000Aull, g_00000001415F6C40);
        return false;
    }
    if (!pConfig->bEnabled)
    {
        tErrors.Report(0x500000012ull, g_00000001415F6C40);
        return false;
    }
    pDevice->Start(pTarget, pConfig->pSettings, Function_141333950(this));
    bStarted = true;
    tErrors.Clear();
    return true;
}

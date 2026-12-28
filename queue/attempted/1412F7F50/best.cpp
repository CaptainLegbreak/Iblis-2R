// iblis: std:c++17
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

extern void* g_0000000141713CB8[];   // 0x0000000141713CB8

struct ILock_1412F7F50
{
    virtual void Slot0();
    virtual void Lock(int nFlags);      // 0x08
    virtual void Unlock();              // 0x10
};

struct ErrorSink_1412F7F50
{
    virtual void Slot0();
    virtual void Report(unsigned long long nError, const char* szText);   // 0x08
    virtual void Clear();                                             // 0x10
};

// The callable the function object holds, inline or on the heap: slot 0 destroys it.
struct Callable_1412F7F50
{
    virtual void Destroy(unsigned int nFlags);
};

// A function object: the callable lives inline (its vtable pointer is the first word) or on the heap when the low
// bit of the first word is set.
struct Function_1412F7F50
{
    union
    {
        Tagged14005F1C0 tTagged;        // 0x00
        const void* pVtbl;
    };
    alignas(8) char aStorage[0x20];     // 0x08

    explicit Function_1412F7F50(void* pBound)
    {
        *(void**)aStorage = pBound;
        pVtbl = g_0000000141713CB8;
    }

    ~Function_1412F7F50()
    {
        Callable_1412F7F50* pHeld = tTagged.bHeap ? (Callable_1412F7F50*)(tTagged.nValue & ~1ull) : (Callable_1412F7F50*)this;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct LockGuard_1412F7F50
{
    ILock_1412F7F50* pLock;

    explicit LockGuard_1412F7F50(ILock_1412F7F50* pTarget) : pLock(pTarget) { pLock->Lock(0); }
    ~LockGuard_1412F7F50() { pLock->Unlock(); }
};

struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14007A040;
// Text with its own storage; the top bit of the capacity says that it is not owned.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void MoveFrom(String_1400357E0& tOther);   // 0x000000014007A040

    __forceinline String_1400357E0& operator=(const String_1400357E0& t) { assign(t.pData, t.nSize); return *this; }
    __forceinline String_1400357E0& operator=(String_1400357E0&& t) { MoveFrom(t); return *this; }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
// Texts by name.
struct Texts
{
    unsigned long long a00[4];

    __forceinline String_1400357E0& operator[](const String_1400357E0& tKey) { return *(String_1400357E0*)sub_0000000140B89240((Map_140B89240*)this, (const String_140C2E2D0*)&tKey); }
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Channel
{
    char a000[0xA8];
    unsigned int bA8 : 4;                   // 0x0A8
    unsigned int bOverride : 1;
    char a0AC[0x1A0 - 0xAC];
    String_1400357E0 tFilter;               // 0x1A0

    __forceinline bool IsOverride() const { return bOverride; }
};
struct Protocol
{
    char a000[0x20];
    String_1400357E0 tGuid;                 // 0x020
    String_1400357E0 tToonName;             // 0x048
    char a070[0x120 - 0x70];
    bool bStarted;                          // 0x120
    void* p128;                             // 0x128
    Channel* pChannel;                      // 0x130

    __forceinline Channel* GetChannel() const
    {
        if (pChannel && pChannel->IsOverride() && g_0000000141DCE268)
            GetCurrentThreadId();
        return pChannel;
    }
};
struct ITransport
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual unsigned short GetPort();       // 0x78
};
struct IDevice
{
    virtual bool IsReady();                 // 0x00
    virtual void Slot08();
    virtual void Slot10();
    virtual void Start(void* p118, void* p110, void* pTarget, Function_1412F7F50&& tOnDone);   // 0x18
};
struct Session_1412F7F50
{
    char a000[0x38];
    ITransport* pTransport;                 // 0x038
    ILock_1412F7F50* pLock;                 // 0x040
    IDevice* pDevice;                       // 0x048
    Protocol* pProtocol;                    // 0x050
    ErrorSink_1412F7F50 tErrors;            // 0x058
    char a060[0x90 - 0x60];
    bool bConnected;                        // 0x090
    void* pTarget;                          // 0x098
    String_1400357E0 tTag;                  // 0x0A0
    char a0C8[0xE8 - 0xC8];
    unsigned short nPort;                   // 0x0E8
    Texts tTexts;                           // 0x0F0
    void* p110;                             // 0x110
    void* p118;                             // 0x118

    __forceinline void StartDevice() { pDevice->Start(p118, p110, &pTarget, Function_1412F7F50(this)); }
    bool sub_00000001412F7F50();
};

// Starts connecting: reports error 13 when it is connected already, 10 when the device isn't ready and 18 when the
// protocol hasn't started; otherwise fills in the texts that describe this side and starts the device.
// 0x00000001412F7F50
bool Session_1412F7F50::sub_00000001412F7F50()
{
    LockGuard_1412F7F50 tGuard(pLock);
    if (bConnected)
    {
        tErrors.Report(0x50000000Dull, "[INTERNAL] Already connected");
        return false;
    }
    if (!pDevice->IsReady())
    {
        tErrors.Report(0x50000000Aull, "[INTERNAL] UPNP not supported");
        return false;
    }
    const Protocol* const pOwn = pProtocol;
    if (!pOwn->bStarted)
    {
        tErrors.Report(0x500000012ull, "[INTERNAL] Local protocol not started");
        return false;
    }
    tTag = static_cast<String_1400357E0&&>(String_1400357E0("CHAT:", 5).append(pOwn->tToonName.pData, pOwn->tToonName.nSize));
    nPort = pTransport->GetPort();
    tTexts[String_1400357E0("toon_name", 9)] = pProtocol->tToonName;
    tTexts[String_1400357E0("guid", 4)] = pProtocol->tGuid;
    tTexts[String_1400357E0("filter", 6)] = pProtocol->GetChannel()->tFilter;
    pDevice->Start(p118, p110, &pTarget, Function_1412F7F50(this));
    return true;
}


template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pObject, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0

struct String_1412D0520
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aLocal[16];                        // 0x18

    template <unsigned long long N>
    String_1412D0520(const char (&szText)[N])
    {
        sub_000000014005CDB0((String_1400357E0*)this, szText, N - 1);
    }
    ~String_1412D0520()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Callable_1412D0520
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

extern void* g_000000014170D4A8[];   // 0x000000014170D4A8

struct Client_1412D0520;

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1412D0520
{
    unsigned long long nWord;
    Client_1412D0520* pCapture;
    char aInline[0x18];

    explicit Function_1412D0520(Client_1412D0520* pClient)
    {
        nWord = (unsigned long long)g_000000014170D4A8;
        pCapture = pClient;
    }
    ~Function_1412D0520()
    {
        Callable_1412D0520* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1412D0520*)(nWord & ~1ull) : (Callable_1412D0520*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct ITransport_1412D0520
{
    virtual void* Connect(const String_1412D0520& sName, int nPort, const Function_1412D0520& fnDone);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Close(void* pConnection);
};

struct Settings_1412D0520
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x17C - 0xAC];
    int nPort;                              // 0x17C

    bool IsLogging() const { return (nFlags >> 4) & 1; }
};

struct Client_1412D0520
{
    int GetPort();
    char pad000[0x180];
    void* p180;                             // 0x180
    char pad188[0x198 - 0x188];
    ITransport_1412D0520* pTransport;       // 0x198
    char pad1A0[0x1E0 - 0x1A0];
    bool bConnected;                        // 0x1E0
    char pad1E1[0x1F8 - 0x1E1];
    Settings_1412D0520* pSettings;          // 0x1F8
    char pad200[0x2D8 - 0x200];
    void* pConnection;                      // 0x2D8
};

inline int Client_1412D0520::GetPort()
{
    if (pSettings && pSettings->IsLogging() && (*(Atomic<long long>*)&g_0000000141DCE268))
        GetCurrentThreadId();
    return pSettings->nPort;
}

struct Client_1412CAA80;
void sub_00000001412CAA80(Client_1412CAA80* pClient);   // 0x00000001412CAA80
struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pPart);   // 0x00000001404881F0

struct Rpc_1412D0520
{
    Client_1412D0520* pClient;              // 0x00
};

// Drops every pending request, then, when there is a connection, closes it and opens a new one to the configured port.
// 0x00000001412D0520
void sub_00000001412D0520(Rpc_1412D0520* pThis)
{
    sub_00000001412CAA80((Client_1412CAA80*)pThis->pClient);
    if (pThis->pClient->p180)
    {
        pThis->pClient->pTransport->Close(pThis->pClient->pConnection);
        Client_1412D0520* pClient = pThis->pClient;
        ITransport_1412D0520* pTransport = LoadB(pClient->pTransport);
        void* (*pfnConnect)(ITransport_1412D0520*, const String_1412D0520&, int, const Function_1412D0520&) =
            (*(void* (***)(ITransport_1412D0520*, const String_1412D0520&, int, const Function_1412D0520&))pTransport)[0];
        pThis->pClient->pConnection = pfnConnect(pTransport, String_1412D0520("WebsocketRpcClient::Reconnect"), pClient->GetPort(), Function_1412D0520(pClient));
    }
    sub_00000001404881F0((SharedPtr_1404881F0*)&pThis->pClient->p180);
    pThis->pClient->bConnected = false;
}

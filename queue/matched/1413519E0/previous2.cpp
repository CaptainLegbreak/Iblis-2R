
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
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
// iblis: differs the same global, seen through the types this unit names

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pObject, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct String_1413519E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aLocal[16];                        // 0x18

    template <unsigned long long N>
    String_1413519E0(const char (&szText)[N])
    {
        sub_000000014005CDA0((String_140035890*)this, szText, N - 1);
    }
    ~String_1413519E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Callable_1413519E0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

extern void* g_00000001417FA6D0[];   // 0x00000001417FA6D0

struct Client_1413519E0;

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1413519E0
{
    unsigned long long nWord;
    Client_1413519E0* pCapture;
    char aInline[0x18];

    explicit Function_1413519E0(Client_1413519E0* pClient)
    {
        nWord = (unsigned long long)g_00000001417FA6D0;
        pCapture = pClient;
    }
    ~Function_1413519E0()
    {
        Callable_1413519E0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1413519E0*)(nWord & ~1ull) : (Callable_1413519E0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct ITransport_1413519E0
{
    virtual void* Connect(const String_1413519E0& sName, int nPort, const Function_1413519E0& fnDone);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Close(void* pConnection);
};

struct Settings_1413519E0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x17C - 0xAC];
    int nPort;                              // 0x17C

    bool IsLogging() const { return (nFlags >> 4) & 1; }
};

struct Client_1413519E0
{
    int GetPort();
    char pad000[0x180];
    void* p180;                             // 0x180
    char pad188[0x198 - 0x188];
    ITransport_1413519E0* pTransport;       // 0x198
    char pad1A0[0x1E0 - 0x1A0];
    bool bConnected;                        // 0x1E0
    char pad1E1[0x1F8 - 0x1E1];
    Settings_1413519E0* pSettings;          // 0x1F8
    char pad200[0x2D8 - 0x200];
    void* pConnection;                      // 0x2D8
};

inline int Client_1413519E0::GetPort()
{
    if (pSettings && pSettings->IsLogging() && (*(Atomic<long long>*)&g_0000000141EBD620))
        GetCurrentThreadId();
    return pSettings->nPort;
}

struct Client_141356120;
void sub_0000000141356120(Client_141356120* pClient);   // 0x0000000141356120
struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pPart);   // 0x00000001404D4910

struct Rpc_1413519E0
{
    Client_1413519E0* pClient;              // 0x00
};

// Drops every pending request, then, when there is a connection, closes it and opens a new one to the configured port.
// 0x00000001413519E0
void sub_00000001413519E0(Rpc_1413519E0* pThis)
{
    sub_0000000141356120((Client_141356120*)pThis->pClient);
    if (pThis->pClient->p180)
    {
        pThis->pClient->pTransport->Close(pThis->pClient->pConnection);
        Client_1413519E0* pClient = pThis->pClient;
        ITransport_1413519E0* pTransport = LoadB(pClient->pTransport);
        void* (*pfnConnect)(ITransport_1413519E0*, const String_1413519E0&, int, const Function_1413519E0&) =
            (*(void* (***)(ITransport_1413519E0*, const String_1413519E0&, int, const Function_1413519E0&))pTransport)[0];
        pThis->pClient->pConnection = pfnConnect(pTransport, String_1413519E0("WebsocketRpcClient::Reconnect"), pClient->GetPort(), Function_1413519E0(pClient));
    }
    sub_00000001404D4910((SharedPtr_1404D4910*)&pThis->pClient->p180);
    pThis->pClient->bConnected = false;
}

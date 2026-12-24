// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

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
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { pData = aBuffer; nSize = 0; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// A counted pointer that doesn't keep its object alive.
struct Weak_1412C3E10
{
    void* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412C3E10() : pObject(nullptr), pRep(nullptr) {}
    Weak_1412C3E10(const Weak_1412C3E10& t) : pObject(t.pObject), pRep(t.pRep)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop, it only decides which values get rbx and rdi (locals, references and helpers were tried first)
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412C3E10()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Address_1412C3E10
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412C3E10() : nKind(0), nIPv4(0), nPort(0) {}
    Address_1412C3E10(const Address_1412C3E10& t) : nKind(t.nKind), tText(t.tText), nIPv4(t.nIPv4), nPort(t.nPort) {}
};
struct Handle_1412BD4C0;
Handle_1412BD4C0* sub_00000001412BD4C0(Handle_1412BD4C0* pThis);   // 0x00000001412BD4C0
struct Handle_1412BD4C0
{
    void* pShared;                          // 0x00

    __forceinline Handle_1412BD4C0() { sub_00000001412BD4C0(this); }
};
struct Queue_1412BF980
{
    char a[0xA0];

    Queue_1412BF980();   // 0x00000001412BF980
};
struct Queue_1412BFDD0
{
    char a[0xA0];

    Queue_1412BFDD0();   // 0x00000001412BFDD0
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* p);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* p);
struct Lock1_1412C3E10
{
    void* p;

    Lock1_1412C3E10() { InitializeSRWLock(this); }
};
struct Lock2_1412C3E10
{
    char a[0x28];

    Lock2_1412C3E10() { InitializeCriticalSection(this); }
};
struct SharedBlock_1401405C0;
struct SharedInt_1401405C0
{
    int* pValue;                            // 0x00
    SharedBlock_1401405C0* pBlock;          // 0x08

    SharedInt_1401405C0(const SharedInt_1401405C0& t);
    ~SharedInt_1401405C0();
};
SharedInt_1401405C0 sub_00000001401405C0();   // 0x00000001401405C0
struct Object_1407AF450;
void sub_00000001407AF450(Object_1407AF450* pObject, void* pValue);   // 0x00000001407AF450
extern const char g_000000014170C9A8[];   // 0x000000014170C9A8
struct Connection_1412C3E10
{
    const void* pVtbl;                      // 0x000
    Object_1407AF450* pHandle;              // 0x008
    Handle_1412BD4C0 tShared;               // 0x010
    void* pLoop;                            // 0x018
    Weak_1412C3E10 tClient;                // 0x020
    Queue_1412BF980 tQueue30;               // 0x030
    Queue_1412BF980 tQueueD0;               // 0x0D0
    Queue_1412BF980 tQueue170;              // 0x170
    Queue_1412BFDD0 tQueue210;              // 0x210
    bool bServer;                           // 0x2B0
    bool bClosed;                           // 0x2B1
    Lock1_1412C3E10 tLock2B8;              // 0x2B8
    Lock2_1412C3E10 tLock2C0;              // 0x2C0
    SharedInt_1401405C0 tCount;             // 0x2E8

    __forceinline Connection_1412C3E10(void* pTheLoop, Weak_1412C3E10 tTheClient, Object_1407AF450* pTheHandle)
        : pVtbl(g_000000014170C9A8), pHandle(pTheHandle), pLoop(pTheLoop), tClient(tTheClient), bServer(false), bClosed(false), tCount(sub_00000001401405C0())
    {
        if (pHandle)
            sub_00000001407AF450(pHandle, this);
    }
};
extern const void* g_000000014170C9E0[];   // 0x000000014170C9E0
struct Client_1412C3E10
{
    const void* pVtbl;                      // 0x000
    void* p08;                              // 0x008
    void* p10;                              // 0x010
    void* pLoop;                            // 0x018
    void* p20;                              // 0x020
    Weak_1412C3E10 tListener;              // 0x028
    Address_1412C3E10 tHost;               // 0x038
    Address_1412C3E10 tLocal;              // 0x070
    void* pA8;                              // 0x0A8
    void* pB0;                              // 0x0B0
    bool bB8;                               // 0x0B8
    Connection_1412C3E10 tConnection;             // 0x0C0

    Client_1412C3E10(void* pTheLoop, void* pThe20, Weak_1412C3E10 tTheListener, Object_1407AF450* pHandle);
};

// A client for a connection that was accepted.
// 0x00000001412C3E10
Client_1412C3E10::Client_1412C3E10(void* pTheLoop, void* pThe20, Weak_1412C3E10 tTheListener, Object_1407AF450* pHandle)
    : pVtbl(g_000000014170C9E0), p08(nullptr), p10(nullptr), pLoop(pTheLoop), p20(pThe20), tListener(tTheListener), pA8(nullptr), pB0(nullptr), bB8(false), tConnection(pTheLoop, tTheListener, pHandle)
{
}

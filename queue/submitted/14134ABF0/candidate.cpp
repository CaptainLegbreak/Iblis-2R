// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { pData = aBuffer; nSize = 0; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// A counted pointer that doesn't keep its object alive.
struct Weak_14134ABF0
{
    void* pObject;                           // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Weak_14134ABF0() : pObject(nullptr), pRep(nullptr) {}
    Weak_14134ABF0(const Weak_14134ABF0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop, it only decides which values get rbx and rdi (locals, references and helpers were tried first)
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_14134ABF0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Address_14134ABF0
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_14134ABF0() : nKind(0), nIPv4(0), nPort(0) {}
    Address_14134ABF0(const Address_14134ABF0& t) : nKind(t.nKind), tText(t.tText), nIPv4(t.nIPv4), nPort(t.nPort) {}
};
struct Handle_141343F60;
Handle_141343F60* sub_0000000141343F60(Handle_141343F60* pThis);   // 0x0000000141343F60
struct Handle_141343F60
{
    void* pShared;                          // 0x00

    __forceinline Handle_141343F60() { sub_0000000141343F60(this); }
};
struct Queue_141346670
{
    char a[0xA0];

    Queue_141346670();   // 0x0000000141346670
};
struct Queue_141346AC0
{
    char a[0xA0];

    Queue_141346AC0();   // 0x0000000141346AC0
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* p);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* p);
struct Lock1_14134ABF0
{
    void* p;

    Lock1_14134ABF0() { InitializeSRWLock(this); }
};
struct Lock2_14134ABF0
{
    char a[0x28];

    Lock2_14134ABF0() { InitializeCriticalSection(this); }
};
struct SharedBlock_14016E820;
struct SharedInt_14016E820
{
    int* pValue;                            // 0x00
    SharedBlock_14016E820* pBlock;          // 0x08

    SharedInt_14016E820(const SharedInt_14016E820& t);
    ~SharedInt_14016E820();
};
SharedInt_14016E820 sub_000000014016E820();   // 0x000000014016E820
struct Object_140820570;
void sub_0000000140820570(Object_140820570* pObject, void* pValue);   // 0x0000000140820570
extern const char g_00000001417F9D50[];   // 0x00000001417F9D50
struct Connection_14134ABF0
{
    const void* pVtbl;                      // 0x000
    Object_140820570* pHandle;              // 0x008
    Handle_141343F60 tShared;               // 0x010
    void* pLoop;                            // 0x018
    Weak_14134ABF0 tClient;                // 0x020
    Queue_141346670 tQueue30;               // 0x030
    Queue_141346670 tQueueD0;               // 0x0D0
    Queue_141346670 tQueue170;              // 0x170
    Queue_141346AC0 tQueue210;              // 0x210
    bool bServer;                           // 0x2B0
    bool bClosed;                           // 0x2B1
    Lock1_14134ABF0 tLock2B8;              // 0x2B8
    Lock2_14134ABF0 tLock2C0;              // 0x2C0
    SharedInt_14016E820 tCount;             // 0x2E8

    __forceinline Connection_14134ABF0(void* pTheLoop, Weak_14134ABF0 tTheClient, Object_140820570* pTheHandle)
        : pVtbl(g_00000001417F9D50), pHandle(pTheHandle), pLoop(pTheLoop), tClient(tTheClient), bServer(false), bClosed(false), tCount(sub_000000014016E820())
    {
        if (pHandle)
            sub_0000000140820570(pHandle, this);
    }
};
extern const void* g_00000001417F9DB8[];   // 0x00000001417F9DB8
struct Client_14134ABF0
{
    const void* pVtbl;                      // 0x000
    void* p08;                              // 0x008
    void* p10;                              // 0x010
    void* pLoop;                            // 0x018
    void* p20;                              // 0x020
    Weak_14134ABF0 tListener;              // 0x028
    Address_14134ABF0 tHost;               // 0x038
    Address_14134ABF0 tLocal;              // 0x070
    void* pA8;                              // 0x0A8
    void* pB0;                              // 0x0B0
    bool bB8;                               // 0x0B8
    Connection_14134ABF0 tConnection;             // 0x0C0

    Client_14134ABF0(void* pTheLoop, void* pThe20, Weak_14134ABF0 tTheListener, Object_140820570* pHandle);
};

// A client for a connection that was accepted.
// 0x000000014134ABF0
Client_14134ABF0::Client_14134ABF0(void* pTheLoop, void* pThe20, Weak_14134ABF0 tTheListener, Object_140820570* pHandle)
    : pVtbl(g_00000001417F9DB8), p08(nullptr), p10(nullptr), pLoop(pTheLoop), p20(pThe20), tListener(tTheListener), pA8(nullptr), pB0(nullptr), bB8(false), tConnection(pTheLoop, tTheListener, pHandle)
{
}

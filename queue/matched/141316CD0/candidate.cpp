// iblis: std:c++17
// Starts listening for secure connections on a host and port, under "tls:host:port" (141316860 without TLS): drops what the server had under that address, makes the listener that hands new
// connections to the given handler, asks the event loop to open it and keeps both.
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    String_0000000140B47220(const String_0000000140B47220& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_141316CD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
    // the same in two steps, for a pointer that is read again from memory after each call
    bool DropUse() { return _InterlockedExchangeAdd(&nUses, -1) - 1 == 0; }
    bool DestroyObject()
    {
        Destroy();
        return _InterlockedExchangeAdd(&nWeaks, -1) - 1 == 0;
    }
};
struct SharedRef_141316CD0
{
    void* pObject;                          // 0x00
    RefCount_141316CD0* pRep;               // 0x08

    SharedRef_141316CD0(void* p, RefCount_141316CD0* r) : pObject(p), pRep(r) {}
    SharedRef_141316CD0(const SharedRef_141316CD0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            pObject = nullptr;
    }
    ~SharedRef_141316CD0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct WeakRef_141316CD0
{
    void* pObject;                          // 0x00
    RefCount_141316CD0* pRep;               // 0x08

    WeakRef_141316CD0(const SharedRef_141316CD0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    WeakRef_141316CD0(const WeakRef_141316CD0& t);
    ~WeakRef_141316CD0();
};

struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};

struct Server_141316CD0;
extern const void* g_0000000141715EF0[];   // 0x0000000141715EF0
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
// Gets the connections accepted on one address and hands them to the handler.
struct Listener_141316CD0
{
    const void* pVtbl;                      // 0x00
    Server_141316CD0* pServer;              // 0x08
    String_0000000140B47220 tAddress;       // 0x10
    bool bSecure;                           // 0x38
    bool b39;                               // 0x39  false; its use isn't known
    Payload_1412F4B00 tHandler;             // 0x40

    Listener_141316CD0(Server_141316CD0* pTheServer, const String_0000000140B47220& tTheAddress, const Payload_1412F4B00& tTheHandler, bool bTheSecure)
        : pVtbl(g_0000000141715EF0), pServer(pTheServer), tAddress(tTheAddress), bSecure(bTheSecure), b39(false), tHandler(tTheHandler) {}
};
struct Counts_141316CD0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    Counts_141316CD0() : nUses(1), nWeaks(1) {}
};
struct Block_141316CD0 : Counts_141316CD0
{
    union { Listener_141316CD0 tObject; };  // 0x10

    ~Block_141316CD0() {}
    Block_141316CD0(Server_141316CD0* pServer, const String_0000000140B47220& tAddress, const Payload_1412F4B00& tHandler, bool bSecure)
    {
        pVtbl = g_0000000141645AF8;
        new (&tObject) Listener_141316CD0(pServer, tAddress, tHandler, bSecure);
    }
    void* operator new(size_t, void* p) noexcept { return p; }
    void operator delete(void*, void*) {}
};
inline SharedRef_141316CD0 MakeListener_141316CD0(Server_141316CD0* pServer, const String_0000000140B47220& tAddress, const Payload_1412F4B00& tHandler, bool bSecure)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_141316CD0), 16);
    Block_141316CD0* pBlock;
    if (!pMemory)
        pBlock = nullptr;
    else
        pBlock = new (pMemory) Block_141316CD0(pServer, tAddress, tHandler, bSecure);
    return SharedRef_141316CD0(&pBlock->tObject, (RefCount_141316CD0*)pBlock);
}
struct TextView_141295590;
struct Address_1412BF430
{
    int nKind;                              // 0x00
    char a04[4];
    char aHost[0x28];                       // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412BF430(const Address_1412BF430& t);
    ~Address_1412BF430();
};
Address_1412BF430 sub_00000001412BF430(const TextView_141295590* pText);   // 0x00000001412BF430

// The event loop; its first slot opens a listening socket for an address.
struct ILoop_141316CD0
{
    virtual SharedRef_141316CD0 Listen(Address_1412BF430 tAddress, WeakRef_141316CD0 tListener);
};

struct Map_1413197C0;
void sub_00000001413197C0(Map_1413197C0* pMap);   // 0x00000001413197C0
struct Connections_141316C00
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Connections_141316C00() : fMaxLoadFactor(1.0f)
    {
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
    }
    ~Connections_141316C00() { sub_00000001413197C0((Map_1413197C0*)this); }
};
// A shared pointer kept as a member.
struct SharedField_141316CD0
{
    void* pObject;                          // 0x00
    RefCount_141316CD0* pRep;               // 0x08

    SharedField_141316CD0(const SharedRef_141316CD0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            pObject = nullptr;
    }
    ~SharedField_141316CD0()
    {
        if (pRep && pRep->DropUse())
        {
            if (pRep->DestroyObject())
                pRep->DeleteThis();
        }
    }
};
struct Peer_141316C00
{
    SharedField_141316CD0 tListener;          // 0x00
    SharedField_141316CD0 tSocket;            // 0x10
    Connections_141316C00 tConnections;     // 0x20

    Peer_141316C00(const SharedRef_141316CD0& a, const SharedRef_141316CD0& b) : tListener(a), tSocket(b) {}
    Peer_141316C00& operator=(Peer_141316C00&& t);   // 0x0000000141316C00
};
struct Value_141319270
{
    void* p00[4];                           // 0x00
    char aTable[0x20];                      // 0x20
};
struct Map_1413193D0;
unsigned long long sub_00000001413193D0(Map_1413193D0* pThis, const String_140C2E2D0& tKey);   // 0x00000001413193D0
// iblis: differs the recorded definition takes the same 16-byte view by value, which is passed as its address
struct Map_141319270
{
    unsigned long long aWords[4];
    Value_141319270& operator[](const String_140C2E2D0& tKey);   // 0x0000000141319270
};

struct Server_141316CD0
{
    char a000[8];
    ILoop_141316CD0* pLoop;                 // 0x008
    char a010[0x148];
    Map_141319270 tPeers;                   // 0x158

    SharedRef_141316CD0 Open(const String_0000000140B47220& tAddress, const SharedRef_141316CD0& tListener)
    {
        return pLoop->Listen(sub_00000001412BF430((const TextView_141295590*)&tAddress), WeakRef_141316CD0(tListener));
    }
    bool sub_0000000141316CD0(const String_140C2E2D0& tHost, unsigned short nPort, const Payload_1412F4B00& tHandler);
};

// 0x0000000141316CD0
bool Server_141316CD0::sub_0000000141316CD0(const String_140C2E2D0& tHost, unsigned short nPort, const Payload_1412F4B00& tHandler)
{
    String_0000000140B47220 tAddress("%s:%d", tHost.pData, nPort);
    String_0000000140B47220 tKey("tls:%s:%d", tHost.pData, nPort);
    sub_00000001413193D0((Map_1413193D0*)&tPeers, *(const String_140C2E2D0*)&tKey);
    SharedRef_141316CD0 tListener = MakeListener_141316CD0(this, tKey, tHandler, true);
    SharedRef_141316CD0 tSocket = Open(tAddress, tListener);
    (Peer_141316C00&)tPeers[*(const String_140C2E2D0*)&tKey] = Peer_141316C00(tListener, tSocket);
    return true;
}

// iblis: std:c++17
// Starts listening for secure connections on a host and port, under "tls:host:port" (1413A55A0 without TLS): drops what the server had under that address, makes the listener that hands new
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_0000000140BC1560
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    String_0000000140BC1560(const String_0000000140BC1560& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_1413A5A10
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
struct SharedRef_1413A5A10
{
    void* pObject;                          // 0x00
    RefCount_1413A5A10* pRep;               // 0x08

    SharedRef_1413A5A10(void* p, RefCount_1413A5A10* r) : pObject(p), pRep(r) {}
    SharedRef_1413A5A10(const SharedRef_1413A5A10& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            pObject = nullptr;
    }
    ~SharedRef_1413A5A10()
    {
        if (pRep)
            pRep->Release();
    }
};
struct WeakRef_1413A5A10
{
    void* pObject;                          // 0x00
    RefCount_1413A5A10* pRep;               // 0x08

    WeakRef_1413A5A10(const SharedRef_1413A5A10& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    WeakRef_1413A5A10(const WeakRef_1413A5A10& t);
    ~WeakRef_1413A5A10();
};

struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};

struct Server_1413A5A10;
extern const void* g_0000000141802F70[];   // 0x0000000141802F70
extern const char g_00000001417320F0[];   // 0x00000001417320F0
// Gets the connections accepted on one address and hands them to the handler.
struct Listener_1413A5A10
{
    const void* pVtbl;                      // 0x00
    Server_1413A5A10* pServer;              // 0x08
    String_0000000140BC1560 tAddress;       // 0x10
    bool bSecure;                           // 0x38
    bool b39;                               // 0x39  false; its use isn't known
    Payload_1413832F0 tHandler;             // 0x40

    Listener_1413A5A10(Server_1413A5A10* pTheServer, const String_0000000140BC1560& tTheAddress, const Payload_1413832F0& tTheHandler, bool bTheSecure)
        : pVtbl(g_0000000141802F70), pServer(pTheServer), tAddress(tTheAddress), bSecure(bTheSecure), b39(false), tHandler(tTheHandler) {}
};
struct Counts_1413A5A10
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    Counts_1413A5A10() : nUses(1), nWeaks(1) {}
};
struct Block_1413A5A10 : Counts_1413A5A10
{
    union { Listener_1413A5A10 tObject; };  // 0x10

    ~Block_1413A5A10() {}
    Block_1413A5A10(Server_1413A5A10* pServer, const String_0000000140BC1560& tAddress, const Payload_1413832F0& tHandler, bool bSecure)
    {
        pVtbl = g_00000001417320F0;
        new (&tObject) Listener_1413A5A10(pServer, tAddress, tHandler, bSecure);
    }
    void* operator new(size_t, void* p) noexcept { return p; }
    void operator delete(void*, void*) {}
};
inline SharedRef_1413A5A10 MakeListener_1413A5A10(Server_1413A5A10* pServer, const String_0000000140BC1560& tAddress, const Payload_1413832F0& tHandler, bool bSecure)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_1413A5A10), 16);
    Block_1413A5A10* pBlock;
    if (!pMemory)
        pBlock = nullptr;
    else
        pBlock = new (pMemory) Block_1413A5A10(pServer, tAddress, tHandler, bSecure);
    return SharedRef_1413A5A10(&pBlock->tObject, (RefCount_1413A5A10*)pBlock);
}
struct TextView_14131BB40;
struct Address_141346120
{
    int nKind;                              // 0x00
    char a04[4];
    char aHost[0x28];                       // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34

    Address_141346120(const Address_141346120& t);
    ~Address_141346120();
};
Address_141346120 sub_0000000141346120(const TextView_14131BB40* pText);   // 0x0000000141346120

// The event loop; its first slot opens a listening socket for an address.
struct ILoop_1413A5A10
{
    virtual SharedRef_1413A5A10 Listen(Address_141346120 tAddress, WeakRef_1413A5A10 tListener);
};

struct Map_1413A8500;
void sub_00000001413A8500(Map_1413A8500* pMap);   // 0x00000001413A8500
struct Connections_1413A5940
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Connections_1413A5940() : fMaxLoadFactor(1.0f)
    {
        nBucketCount = 8;
        nSize = 0;
        ppBuckets = nullptr;
    }
    ~Connections_1413A5940() { sub_00000001413A8500((Map_1413A8500*)this); }
};
// A shared pointer kept as a member.
struct SharedField_1413A5A10
{
    void* pObject;                          // 0x00
    RefCount_1413A5A10* pRep;               // 0x08

    SharedField_1413A5A10(const SharedRef_1413A5A10& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            pObject = nullptr;
    }
    ~SharedField_1413A5A10()
    {
        if (pRep && pRep->DropUse())
        {
            if (pRep->DestroyObject())
                pRep->DeleteThis();
        }
    }
};
struct Peer_1413A5940
{
    SharedField_1413A5A10 tListener;          // 0x00
    SharedField_1413A5A10 tSocket;            // 0x10
    Connections_1413A5940 tConnections;     // 0x20

    Peer_1413A5940(const SharedRef_1413A5A10& a, const SharedRef_1413A5A10& b) : tListener(a), tSocket(b) {}
    Peer_1413A5940& operator=(Peer_1413A5940&& t);   // 0x00000001413A5940
};
struct Value_1413A7FB0
{
    void* p00[4];                           // 0x00
    char aTable[0x20];                      // 0x20
};
struct Map_1413A8110;
unsigned long long sub_00000001413A8110(Map_1413A8110* pThis, const String_140CA9E50& tKey);   // 0x00000001413A8110
// iblis: differs the recorded definition takes the same 16-byte view by value, which is passed as its address
struct Map_1413A7FB0
{
    unsigned long long aWords[4];
    Value_1413A7FB0& operator[](const String_140CA9E50& tKey);   // 0x00000001413A7FB0
};

struct Server_1413A5A10
{
    char a000[8];
    ILoop_1413A5A10* pLoop;                 // 0x008
    char a010[0x148];
    Map_1413A7FB0 tPeers;                   // 0x158

    SharedRef_1413A5A10 Open(const String_0000000140BC1560& tAddress, const SharedRef_1413A5A10& tListener)
    {
        return pLoop->Listen(sub_0000000141346120((const TextView_14131BB40*)&tAddress), WeakRef_1413A5A10(tListener));
    }
    bool sub_00000001413A5A10(const String_140CA9E50& tHost, unsigned short nPort, const Payload_1413832F0& tHandler);
};

// 0x00000001413A5A10
bool Server_1413A5A10::sub_00000001413A5A10(const String_140CA9E50& tHost, unsigned short nPort, const Payload_1413832F0& tHandler)
{
    String_0000000140BC1560 tAddress("%s:%d", tHost.pData, nPort);
    String_0000000140BC1560 tKey("tls:%s:%d", tHost.pData, nPort);
    sub_00000001413A8110((Map_1413A8110*)&tPeers, *(const String_140CA9E50*)&tKey);
    SharedRef_1413A5A10 tListener = MakeListener_1413A5A10(this, tKey, tHandler, true);
    SharedRef_1413A5A10 tSocket = Open(tAddress, tListener);
    (Peer_1413A5940&)tPeers[*(const String_140CA9E50*)&tKey] = Peer_1413A5940(tListener, tSocket);
    return true;
}

// Makes a shared session of the web server's text protocol: which server, peer and name it belongs to, a copy of the
// protocol's callback, a weak reference to its connection and its text buffer; tells the callback that it has begun.
// iblis: std:c++17
#include <new>
#include <intrin.h>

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

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_140035890(const struct String_140CA9E50& t);
};
struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
inline String_140035890::String_140035890(const String_140CA9E50& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }

struct RefCount_1413A8A90
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefCount_1413A8A90() : nUses(1), nWeaks(1) {}
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void DeleteThis() { (*reinterpret_cast<void (***)(RefCount_1413A8A90*)>(this))[3](this); }
};
struct WeakRef_1413A8A90
{
    void* pObject;                          // 0x00
    RefCount_1413A8A90* pRep;               // 0x08

    WeakRef_1413A8A90(const WeakRef_1413A8A90& t) : pObject(t.pObject), pRep(t.pRep)
    {
        for (int nNone = 0; nNone < 0; ++nNone) {}   // does nothing: only keeps both copied fields in memory across the count
        if (t.pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    ~WeakRef_1413A8A90()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
};
struct SharedRef_1413A8A90
{
    void* pObject;                          // 0x00
    RefCount_1413A8A90* pRep;               // 0x08

    SharedRef_1413A8A90(void* p, RefCount_1413A8A90* r) : pObject(p), pRep(r) {}
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140088E90()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bLocal = 1;
        *pData = 0;
    }
    ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String_140088E90&& tOther);   // 0x0000000140088E90
};

struct Address_13463A0
{
    unsigned int nType;                     // 0x00
    unsigned int nPad;                      // 0x04
    char* pName;                            // 0x08
    unsigned long long nNameSize;           // 0x10
    long long nNameCapacity;                // 0x18, top bit set when the storage is not owned
    char aName[16];                         // 0x20
    unsigned int nIp;                       // 0x30
    unsigned short nPort;                   // 0x34

    String_140088E90 sub_00000001413463A0() const;   // 0x00000001413463A0
    ~Address_13463A0()
    {
        if (nNameCapacity >= 0)
        {
            char* pOld = pName;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct RefCount_1405587A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool IncrefNz()
    {
        long nCount;
        do
        {
            nCount = *(volatile long*)&nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    void Release()
    {
        const long nLeftUses = _InterlockedDecrement(&nUses); if (nLeftUses == 0)
        {
            Dispose();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1); const long nLeft = nOld - 1;
            if (nLeft == 0)
                Destroy();
        }
    }
};

struct Socket_1413A7BD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Address_13463A0 GetAddress();
};

struct WeakRef_1413A7BD0
{
    Socket_1413A7BD0* pObject;              // 0x00
    RefCount_1405587A0* pRep;               // 0x08

    WeakRef_1413A7BD0(const WeakRef_1413A7BD0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};
struct Ref_1413A7BD0
{
    Socket_1413A7BD0* pObject;
    RefCount_1405587A0* pRep;

    Ref_1413A7BD0(const WeakRef_1413A7BD0& tWeak) : pObject(nullptr), pRep(tWeak.pRep)
    {
        if (pRep && pRep->IncrefNz())
            pObject = tWeak.pObject;
        else
            pRep = nullptr;
    }
    ~Ref_1413A7BD0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Object_1413A7BD0
{
    String_140088E90 tName;                 // 0x00
    WeakRef_1413A7BD0 tSocket;              // 0x28
    String_140088E90 tAddress;              // 0x38

    __declspec(noinline) Object_1413A7BD0(const WeakRef_1413A7BD0& tSocketIn);
};

// Keeps a weak reference to the socket and, while it is alive, the text of its address.
// 0x00000001413A7BD0
Object_1413A7BD0::Object_1413A7BD0(const WeakRef_1413A7BD0& tSocketIn) : tSocket(tSocketIn)
{
    Ref_1413A7BD0 tRef(tSocket);
    if (tRef.pObject)
        tAddress.MoveFrom(tRef.pObject->GetAddress().sub_00000001413463A0());
}

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Target_1413A8A90
{
    virtual void Slot0();
    virtual void Invoke(const int& nEvent, SharedRef_1413A8A90& tText);
};
// The callable kept in a session: the target itself, or a pointer to it with the low bit set.
struct Callable_1413A8A90
{
    unsigned long long aWords[5];

    Callable_1413A8A90(const Callable_1413A8A90& t)
    {
        aWords[0] = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&t);
    }
    Target_1413A8A90* Target()
    {
        if (*(unsigned char*)this & 1)
            return (Target_1413A8A90*)(aWords[0] & ~1ull);
        return (Target_1413A8A90*)this;
    }
    void operator()(int nEvent, SharedRef_1413A8A90& tText) { Target()->Invoke(nEvent, tText); }
};

extern const void* g_0000000141802E70[];   // 0x0000000141802E70
extern const void* g_0000000141802F30[];   // 0x0000000141802F30

// A shared object with its counts in front of it.
template <class T> struct Shared_1413A8A90 : RefCount_1413A8A90
{
    union { T tValue; };                    // 0x10

    template <class... A> __forceinline Shared_1413A8A90(const void* const* pTheVtbl, A&&... tArgs)
    {
        pVtbl = pTheVtbl;
        new (&tValue) T(tArgs...);
    }
    ~Shared_1413A8A90() {}
};
template <class T, class... A> __forceinline SharedRef_1413A8A90 Make_1413A8A90(const void* const* pVtbl, A&&... tArgs)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Shared_1413A8A90<T>), 0x10);
    Shared_1413A8A90<T>* pNew = pMemory ? new (pMemory) Shared_1413A8A90<T>(pVtbl, tArgs...) : 0;
    return SharedRef_1413A8A90(&pNew->tValue, pNew);
}

struct Server_1413A74C0;
struct Session_1413A8A90
{
    Server_1413A74C0* pServer;              // 0x00
    String_140035890 tPeer;                 // 0x08
    String_140035890 tName;                 // 0x30
    Callable_1413A8A90 tCallback;           // 0x58
    WeakRef_1413A8A90 tConnection;          // 0x80
    SharedRef_1413A8A90 tText;              // 0x90

    __forceinline Session_1413A8A90(Server_1413A74C0* pTheServer, const String_140CA9E50& tThePeer, const String_140CA9E50& tTheName, const Callable_1413A8A90& tTheCallback, WeakRef_1413A8A90 tTheConnection)
        : pServer(pTheServer), tPeer(tThePeer), tName(tTheName), tCallback(tTheCallback), tConnection(tTheConnection),
          tText(Make_1413A8A90<Object_1413A7BD0>(g_0000000141802F30, (const WeakRef_1413A7BD0&)tTheConnection))
    {
        tCallback(0, tText);
    }
};

struct SharedPtr_140097000;
// 0x00000001413A8A90
SharedPtr_140097000* sub_00000001413A8A90(SharedPtr_140097000* pResult, Server_1413A74C0* pServer, const String_140CA9E50* pPeer, const String_140CA9E50* pName, void* pProtocol, SharedPtr_140097000* pConnection)
{
    new (pResult) SharedRef_1413A8A90(Make_1413A8A90<Session_1413A8A90>(g_0000000141802E70, pServer, *pPeer, *pName, *(const Callable_1413A8A90*)pProtocol, *(const WeakRef_1413A8A90*)pConnection));
    return pResult;
}

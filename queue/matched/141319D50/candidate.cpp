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

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1400357E0(const struct String_140C2E2D0& t);
};
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const String_140C2E2D0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }

struct RefCount_141319D50
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefCount_141319D50() : nUses(1), nWeaks(1) {}
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void DeleteThis() { (*reinterpret_cast<void (***)(RefCount_141319D50*)>(this))[3](this); }
};
struct WeakRef_141319D50
{
    void* pObject;                          // 0x00
    RefCount_141319D50* pRep;               // 0x08

    WeakRef_141319D50(const WeakRef_141319D50& t) : pObject(t.pObject), pRep(t.pRep)
    {
        for (int nNone = 0; nNone < 0; ++nNone) {}   // does nothing: only keeps both copied fields in memory across the count
        if (t.pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    ~WeakRef_141319D50()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
};
struct SharedRef_141319D50
{
    void* pObject;                          // 0x00
    RefCount_141319D50* pRep;               // 0x08

    SharedRef_141319D50(void* p, RefCount_141319D50* r) : pObject(p), pRep(r) {}
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bLocal = 1;
        *pData = 0;
    }
    ~String_14007A040()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    void MoveFrom(String_14007A040&& tOther);   // 0x000000014007A040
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

    String_14007A040 sub_00000001412BF6B0() const;   // 0x00000001412BF6B0
    ~Address_13463A0()
    {
        if (nNameCapacity >= 0)
        {
            char* pOld = pName;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct RefCount_1404E9F00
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

struct Socket_141318E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Address_13463A0 GetAddress();
};

struct WeakRef_141318E90
{
    Socket_141318E90* pObject;              // 0x00
    RefCount_1404E9F00* pRep;               // 0x08

    WeakRef_141318E90(const WeakRef_141318E90& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};
struct Ref_141318E90
{
    Socket_141318E90* pObject;
    RefCount_1404E9F00* pRep;

    Ref_141318E90(const WeakRef_141318E90& tWeak) : pObject(nullptr), pRep(tWeak.pRep)
    {
        if (pRep && pRep->IncrefNz())
            pObject = tWeak.pObject;
        else
            pRep = nullptr;
    }
    ~Ref_141318E90()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Object_141318E90
{
    String_14007A040 tName;                 // 0x00
    WeakRef_141318E90 tSocket;              // 0x28
    String_14007A040 tAddress;              // 0x38

    __declspec(noinline) Object_141318E90(const WeakRef_141318E90& tSocketIn);
};

// Keeps a weak reference to the socket and, while it is alive, the text of its address.
// 0x0000000141318E90
Object_141318E90::Object_141318E90(const WeakRef_141318E90& tSocketIn) : tSocket(tSocketIn)
{
    Ref_141318E90 tRef(tSocket);
    if (tRef.pObject)
        tAddress.MoveFrom(tRef.pObject->GetAddress().sub_00000001412BF6B0());
}

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct Target_141319D50
{
    virtual void Slot0();
    virtual void Invoke(const int& nEvent, SharedRef_141319D50& tText);
};
// The callable kept in a session: the target itself, or a pointer to it with the low bit set.
struct Callable_141319D50
{
    unsigned long long aWords[5];

    Callable_141319D50(const Callable_141319D50& t)
    {
        aWords[0] = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&t);
    }
    Target_141319D50* Target()
    {
        if (*(unsigned char*)this & 1)
            return (Target_141319D50*)(aWords[0] & ~1ull);
        return (Target_141319D50*)this;
    }
    void operator()(int nEvent, SharedRef_141319D50& tText) { Target()->Invoke(nEvent, tText); }
};

extern const void* g_0000000141715E90[];   // 0x0000000141715E90
extern const void* g_0000000141715EB0[];   // 0x0000000141715EB0

// A shared object with its counts in front of it.
template <class T> struct Shared_141319D50 : RefCount_141319D50
{
    union { T tValue; };                    // 0x10

    template <class... A> __forceinline Shared_141319D50(const void* const* pTheVtbl, A&&... tArgs)
    {
        pVtbl = pTheVtbl;
        new (&tValue) T(tArgs...);
    }
    ~Shared_141319D50() {}
};
template <class T, class... A> __forceinline SharedRef_141319D50 Make_141319D50(const void* const* pVtbl, A&&... tArgs)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Shared_141319D50<T>), 0x10);
    Shared_141319D50<T>* pNew = pMemory ? new (pMemory) Shared_141319D50<T>(pVtbl, tArgs...) : 0;
    return SharedRef_141319D50(&pNew->tValue, pNew);
}

struct Server_141318780;
struct Session_141319D50
{
    Server_141318780* pServer;              // 0x00
    String_1400357E0 tPeer;                 // 0x08
    String_1400357E0 tName;                 // 0x30
    Callable_141319D50 tCallback;           // 0x58
    WeakRef_141319D50 tConnection;          // 0x80
    SharedRef_141319D50 tText;              // 0x90

    __forceinline Session_141319D50(Server_141318780* pTheServer, const String_140C2E2D0& tThePeer, const String_140C2E2D0& tTheName, const Callable_141319D50& tTheCallback, WeakRef_141319D50 tTheConnection)
        : pServer(pTheServer), tPeer(tThePeer), tName(tTheName), tCallback(tTheCallback), tConnection(tTheConnection),
          tText(Make_141319D50<Object_141318E90>(g_0000000141715EB0, (const WeakRef_141318E90&)tTheConnection))
    {
        tCallback(0, tText);
    }
};

struct SharedPtr_1400869B0;
// 0x0000000141319D50
SharedPtr_1400869B0* sub_0000000141319D50(SharedPtr_1400869B0* pResult, Server_141318780* pServer, const String_140C2E2D0* pPeer, const String_140C2E2D0* pName, void* pProtocol, SharedPtr_1400869B0* pConnection)
{
    new (pResult) SharedRef_141319D50(Make_141319D50<Session_141319D50>(g_0000000141715E90, pServer, *pPeer, *pName, *(const Callable_141319D50*)pProtocol, *(const WeakRef_141319D50*)pConnection));
    return pResult;
}

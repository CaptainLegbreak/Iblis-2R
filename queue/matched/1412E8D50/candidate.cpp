// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

struct Address_1412BF430
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
struct TextView_141295590;
Address_1412BF430 sub_00000001412BF430(const TextView_141295590* pText);   // 0x00000001412BF430
struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    SharedPtr_1400869B0(void* p, RefCount_00000001407D5F40* pR) { pRep = pR; pObject = p; }
    void Set(void* p, RefCount_00000001407D5F40* pR) { pObject = p; pRep = pR; }
    SharedPtr_1400869B0() : pObject(nullptr), pRep(nullptr) {}
    SharedPtr_1400869B0(SharedPtr_1400869B0&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    SharedPtr_1400869B0& operator=(SharedPtr_1400869B0&& t) { return *sub_00000001400869B0(this, &t); }
    ~SharedPtr_1400869B0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Table_1412E8D50
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_1412E8D50() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Service_1412E8D50;
struct Listener_1412E8D50
{
    virtual void Slot0();   // 0x000000014005F160

    Service_1412E8D50* pService;           // 0x08

    Listener_1412E8D50(Service_1412E8D50* p) : pService(p) {}
};
struct RefBase_1412E8D50
{
    virtual void Destroy();   // 0x000000014006E660

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_1412E8D50() : nUses(1), nWeaks(1) {}
};
struct Block_1412E8D50 : RefBase_1412E8D50
{
    Listener_1412E8D50 tListener;          // 0x10

    Block_1412E8D50(Service_1412E8D50* p) : tListener(p) {}
    void Destroy() override;   // 0x000000014006E660
};
struct Weak_1412E8D50
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    explicit Weak_1412E8D50(const SharedPtr_1400869B0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    Weak_1412E8D50(Weak_1412E8D50&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    ~Weak_1412E8D50()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Factory_1412E8D50
{
    virtual SharedPtr_1400869B0 Create(Address_1412BF430 tAddress, Weak_1412E8D50 tListener);
};
struct ServiceBase_1412E8D50
{
    virtual void Slot0();   // 0x00000001412E8F40
};
struct Service_1412E8D50 : ServiceBase_1412E8D50
{
    Factory_1412E8D50* pFactory;           // 0x08
    Table_1412E8D50 t10;                   // 0x10
    SharedPtr_1400869B0 tListener;          // 0x30
    SharedPtr_1400869B0 tSocket;            // 0x40
    Table_1412E8D50 t50;                   // 0x50
    bool b70 = false;                       // 0x70
    bool b71 = false;                       // 0x71

    Service_1412E8D50(Factory_1412E8D50* p);
    void Slot0() override;   // 0x00000001412E8F40
};
inline SharedPtr_1400869B0 Make_1412E8D50(Service_1412E8D50* p)
{
    Block_1412E8D50* pBlock = new Block_1412E8D50(p);
    SharedPtr_1400869B0 t;
    t.Set(&pBlock->tListener, reinterpret_cast<RefCount_00000001407D5F40*>(pBlock));
    return t;
}

// Makes the service, with a socket on any address and port that calls it back.
// 0x00000001412E8D50
Service_1412E8D50::Service_1412E8D50(Factory_1412E8D50* p) : pFactory(p), tListener(Make_1412E8D50(this))
{
    tSocket = pFactory->Create(sub_00000001412BF430(reinterpret_cast<const TextView_141295590*>(&static_cast<const String_1400357E0&>(String_1400357E0("0.0.0.0:0", 9)))), Weak_1412E8D50(tListener));
}

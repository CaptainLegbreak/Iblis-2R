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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

struct Address_141346120
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
struct TextView_14131BB40;
Address_141346120 sub_0000000141346120(const TextView_14131BB40* pText);   // 0x0000000141346120
struct SharedPtr_140097000;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    SharedPtr_140097000(void* p, RefCount_0000000140847080* pR) { pRep = pR; pObject = p; }
    void Set(void* p, RefCount_0000000140847080* pR) { pObject = p; pRep = pR; }
    SharedPtr_140097000() : pObject(nullptr), pRep(nullptr) {}
    SharedPtr_140097000(SharedPtr_140097000&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    SharedPtr_140097000& operator=(SharedPtr_140097000&& t) { return *sub_0000000140097000(this, &t); }
    ~SharedPtr_140097000()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Table_1413779A0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_1413779A0() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Service_1413779A0;
struct Listener_1413779A0
{
    virtual void Slot0();   // 0x000000014005F380

    Service_1413779A0* pService;           // 0x08

    Listener_1413779A0(Service_1413779A0* p) : pService(p) {}
};
struct RefBase_1413779A0
{
    virtual void Destroy();   // 0x00000001400784A0

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_1413779A0() : nUses(1), nWeaks(1) {}
};
struct Block_1413779A0 : RefBase_1413779A0
{
    Listener_1413779A0 tListener;          // 0x10

    Block_1413779A0(Service_1413779A0* p) : tListener(p) {}
    void Destroy() override;   // 0x00000001400784A0
};
struct Weak_1413779A0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    explicit Weak_1413779A0(const SharedPtr_140097000& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    Weak_1413779A0(Weak_1413779A0&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    ~Weak_1413779A0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Factory_1413779A0
{
    virtual SharedPtr_140097000 Create(Address_141346120 tAddress, Weak_1413779A0 tListener);
};
struct ServiceBase_1413779A0
{
    virtual void Slot0();   // 0x0000000141377B90
};
struct Service_1413779A0 : ServiceBase_1413779A0
{
    Factory_1413779A0* pFactory;           // 0x08
    Table_1413779A0 t10;                   // 0x10
    SharedPtr_140097000 tListener;          // 0x30
    SharedPtr_140097000 tSocket;            // 0x40
    Table_1413779A0 t50;                   // 0x50
    bool b70 = false;                       // 0x70
    bool b71 = false;                       // 0x71

    Service_1413779A0(Factory_1413779A0* p);
    void Slot0() override;   // 0x0000000141377B90
};
inline SharedPtr_140097000 Make_1413779A0(Service_1413779A0* p)
{
    Block_1413779A0* pBlock = new Block_1413779A0(p);
    SharedPtr_140097000 t;
    t.Set(&pBlock->tListener, reinterpret_cast<RefCount_0000000140847080*>(pBlock));
    return t;
}

// Makes the service, with a socket on any address and port that calls it back.
// 0x00000001413779A0
Service_1413779A0::Service_1413779A0(Factory_1413779A0* p) : pFactory(p), tListener(Make_1413779A0(this))
{
    tSocket = pFactory->Create(sub_0000000141346120(reinterpret_cast<const TextView_14131BB40*>(&static_cast<const String_140035890&>(String_140035890("0.0.0.0:0", 9)))), Weak_1413779A0(tListener));
}

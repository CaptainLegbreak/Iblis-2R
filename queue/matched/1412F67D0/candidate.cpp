// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
template<class T> struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared() : pObject(nullptr), pRep(nullptr) {}
    Shared(const Shared& t);
    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    ~Shared()
    {
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->Release();
    }
    __forceinline Shared& operator=(Shared&& t) { return *reinterpret_cast<Shared*>(sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&t))); }
    __forceinline void Set(T* p, IRefCount* r)
    {
        IRefCount* const pOld = pRep;
        pObject = p;
        pRep = r;
        if (pOld)
            pOld->Release();
    }
};
template<class T> struct Weak
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Weak(const Shared<T>& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    Weak(const Weak& t);
    ~Weak();
};
struct String_1412F27F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1412F27F0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    String_1412F27F0(const String_1412F27F0& t);
    ~String_1412F27F0();
};
// A host and port: kind 2, the host text, the address and the port.
struct Address_1412BF6B0
{
    int nKind;                              // 0x00
    String_1412F27F0 tHost;                 // 0x08
    unsigned int nAddress;                  // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412BF6B0(unsigned int n, unsigned short nP) { nKind = 2; nAddress = n; nPort = nP; }

    static __forceinline Address_1412BF6B0 Any(const unsigned short& nP) { Address_1412BF6B0 t(0, nP); return t; }
    Address_1412BF6B0(const Address_1412BF6B0& t);
};
struct Observer;
struct IConnection;
struct IServer
{
    virtual Shared<IConnection> Listen(Address_1412BF6B0 tAddress, Weak<Observer> tObserver);
};
struct Host
{
    Shared<Observer> tObserver;             // 0x00
    Shared<IConnection> tListener;          // 0x10

};
struct IProgress
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Report(unsigned long long nId, int nLevel, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nId);
};
struct GameMaster
{
    char a000[0x30];
    IServer* pSockets;                  // 0x030
    char a038[0x210 - 0x38];
    IProgress tProgress;                    // 0x210
};
struct OnBind
{
    void* p00;                              // 0x00
    GameMaster* pMaster;                    // 0x08
    const unsigned long long* pId;          // 0x10
    Shared<IConnection>* pConnection;       // 0x18
    const Shared<Observer>* pObserver;      // 0x20

    void sub_00000001412F67D0();
};

// The wanted port could not be had: says so, and listens on any port instead.
// 0x00000001412F67D0
void OnBind::sub_00000001412F67D0()
{
    pMaster->tProgress.Report(*pId, 3, "\tFailed. Trying any port.", "Bind.Failure");
    *pConnection = pMaster->pSockets->Listen(Address_1412BF6B0::Any(0), Weak<Observer>(*pObserver));
}

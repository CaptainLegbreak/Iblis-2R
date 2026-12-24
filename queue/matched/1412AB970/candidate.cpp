// iblis: std:c++17
#include <string.h>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_000000014169B820[];   // 0x000000014169B820
struct DefaultAllocator
{
    const void* pVtbl;
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141E3F510
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
ProtoString_14132B2C0* GetEmptyString();   // 0x00000001406A3620
// iblis: differs the others declare it as string const&(), this function needs the members
struct Lock_1412AB970
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1412AB970
{
    Lock_1412AB970* p;                              // 0x00

    Guard_1412AB970(Lock_1412AB970* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412AB970() { p->Leave(); }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412AB970
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412AB970
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1412AB970()
    {
        Target_1412AB970* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1412AB970*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1412AB970*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Payload_1412F4B00;
struct Client_141326950
{
    void sub_000000014136C4B0(void* pTarget, Payload_1412F4B00& tHandler);   // 0x000000014136C4B0

    char a00[0x18];                         // 0x00
};
extern const char g_000000014171D5B8[];   // 0x000000014171D5B8
extern const char g_000000014170B310[];   // 0x000000014170B310
// iblis: differs the others declare it as void*[], this function needs the members
struct Message_141397950;
void sub_000000014136B940(Message_141397950* pMessage);   // 0x000000014136B940
extern "C" void* memset(void* p, int n, unsigned long long nSize);
struct Request_1412AB970
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pFirst;          // 0x38
    ProtoString_14132B2C0* pSecond;         // 0x40

    Request_1412AB970() : pVtbl(g_000000014171D5B8) { SharedCtor(); }
    void SharedCtor()
    {
        GetEmptyString();
        nCachedSize = 0;
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        pFirst = pEmpty;
        pSecond = pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_1412AB970() { sub_000000014136B940(reinterpret_cast<Message_141397950*>(this)); }
    void SetFirst(const char* pText)
    {
        aHasBits[0] |= 1;
        if (g_0000000141CFBD30 == pFirst)
            pFirst = reinterpret_cast<ProtoString_14132B2C0*>(new String_1400357E0);
        reinterpret_cast<String_1400357E0*>(pFirst)->assign(pText, *pText ? strlen(pText) : 0);
    }
    void SetSecond(const char* pText)
    {
        aHasBits[0] |= 2;
        if (pSecond == g_0000000141CFBD30)
            pSecond = reinterpret_cast<ProtoString_14132B2C0*>(new String_1400357E0);
        reinterpret_cast<String_1400357E0*>(pSecond)->assign(pText, *pText ? strlen(pText) : 0);
    }
};
struct Service_1412AB970
{
    void* p00;                              // 0x00
    Client_141326950 tClient;               // 0x08
    Lock_1412AB970* pLock;                          // 0x20

    bool Rename(void* pContext, const char* pFirst, const char* pSecond);
};
struct Fn_1412AB970
{
    Service_1412AB970* pService;                    // 0x00
    void* pContext;                         // 0x08
    const char* pFirst;                     // 0x10
};
struct ImplBase_1412AB970
{
    virtual void DeletingDestructor();
};
struct Impl_1412AB970 : Fn_1412AB970
{
};
struct ImplVt_1412AB970
{
    const void* pVtbl;                      // 0x00
    Fn_1412AB970 tFn;                               // 0x08

    ImplVt_1412AB970(Fn_1412AB970 t) : tFn(t) { pVtbl = g_000000014170B310; }
};
struct Callback2_1412AB970 : Callback_1412AB970
{
    Callback2_1412AB970(Fn_1412AB970 t) { new (aWords) ImplVt_1412AB970(t); }
};

// Under the lock: asks the server to store a name with its text, or says that one of them is missing.
// 0x00000001412AB970
bool Service_1412AB970::Rename(void* pContext, const char* pFirst, const char* pSecond)
{
    Guard_1412AB970 tGuard(pLock);
    if (!pFirst || !pSecond)
        return false;
    Request_1412AB970 tRequest;
    tRequest.SetFirst(pFirst);
    tRequest.SetSecond(pSecond);
    alignas(16) Fn_1412AB970 tBound = {this, pContext, pFirst};
    tClient.sub_000000014136C4B0(&tRequest, reinterpret_cast<Payload_1412F4B00&>(static_cast<Callback2_1412AB970&&>(Callback2_1412AB970(tBound))));
    return true;
}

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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct DefaultAllocator
{
    const void* pVtbl;
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* GetEmptyString();   // 0x0000000140713320
// iblis: differs the others declare it as string const&(), this function needs the members
struct Lock_1413324A0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1413324A0
{
    Lock_1413324A0* p;                              // 0x00

    Guard_1413324A0(Lock_1413324A0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1413324A0() { p->Leave(); }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_1413324A0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1413324A0
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1413324A0()
    {
        Target_1413324A0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1413324A0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1413324A0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Payload_1413832F0;
struct Client_1413B4CD0
{
    void sub_00000001413FB2B0(void* pTarget, Payload_1413832F0& tHandler);   // 0x00000001413FB2B0

    char a00[0x18];                         // 0x00
};
extern const char g_000000014180A418[];   // 0x000000014180A418
extern const char g_00000001417F88D8[];   // 0x00000001417F88D8
// iblis: differs the others declare it as void*[], this function needs the members
struct Message_141426780;
void sub_00000001413FA740(Message_141426780* pMessage);   // 0x00000001413FA740
extern "C" void* memset(void* p, int n, unsigned long long nSize);
struct Request_1413324A0
{
    const void* pVtbl;                      // 0x00
    String_140035890 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pFirst;          // 0x38
    ProtoString_1413B9650* pSecond;         // 0x40

    Request_1413324A0() : pVtbl(g_000000014180A418) { SharedCtor(); }
    void SharedCtor()
    {
        GetEmptyString();
        nCachedSize = 0;
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        pFirst = pEmpty;
        pSecond = pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_1413324A0() { sub_00000001413FA740(reinterpret_cast<Message_141426780*>(this)); }
    void SetFirst(const char* pText)
    {
        aHasBits[0] |= 1;
        if (g_0000000141DEAF58 == pFirst)
            pFirst = reinterpret_cast<ProtoString_1413B9650*>(new String_140035890);
        reinterpret_cast<String_140035890*>(pFirst)->assign(pText, *pText ? strlen(pText) : 0);
    }
    void SetSecond(const char* pText)
    {
        aHasBits[0] |= 2;
        if (pSecond == g_0000000141DEAF58)
            pSecond = reinterpret_cast<ProtoString_1413B9650*>(new String_140035890);
        reinterpret_cast<String_140035890*>(pSecond)->assign(pText, *pText ? strlen(pText) : 0);
    }
};
struct Service_1413324A0
{
    void* p00;                              // 0x00
    Client_1413B4CD0 tClient;               // 0x08
    Lock_1413324A0* pLock;                          // 0x20

    bool Rename(void* pContext, const char* pFirst, const char* pSecond);
};
struct Fn_1413324A0
{
    Service_1413324A0* pService;                    // 0x00
    void* pContext;                         // 0x08
    const char* pFirst;                     // 0x10
};
struct ImplBase_1413324A0
{
    virtual void DeletingDestructor();
};
struct Impl_1413324A0 : Fn_1413324A0
{
};
struct ImplVt_1413324A0
{
    const void* pVtbl;                      // 0x00
    Fn_1413324A0 tFn;                               // 0x08

    ImplVt_1413324A0(Fn_1413324A0 t) : tFn(t) { pVtbl = g_00000001417F88D8; }
};
struct Callback2_1413324A0 : Callback_1413324A0
{
    Callback2_1413324A0(Fn_1413324A0 t) { new (aWords) ImplVt_1413324A0(t); }
};

// Under the lock: asks the server to store a name with its text, or says that one of them is missing.
// 0x00000001413324A0
bool Service_1413324A0::Rename(void* pContext, const char* pFirst, const char* pSecond)
{
    Guard_1413324A0 tGuard(pLock);
    if (!pFirst || !pSecond)
        return false;
    Request_1413324A0 tRequest;
    tRequest.SetFirst(pFirst);
    tRequest.SetSecond(pSecond);
    alignas(16) Fn_1413324A0 tBound = {this, pContext, pFirst};
    tClient.sub_00000001413FB2B0(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_1413324A0&&>(Callback2_1413324A0(tBound))));
    return true;
}

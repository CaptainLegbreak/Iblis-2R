#include <new>
#include <string.h>
struct Lock_1413713F0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1413713F0
{
    Lock_1413713F0* p;

    Guard_1413713F0(Lock_1413713F0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1413713F0() { p->Leave(); }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Payload_1413832F0;
struct Client_1413B4CD0
{
    void sub_0000000141401DE0(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141401DE0

    char unk0x00[0x28];
};

struct Target_1413713F0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1413713F0
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_1413713F0()
    {
        Target_1413713F0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_1413713F0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_1413713F0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Group_1413713F0
{
    char unk0x00[0x14];
    bool bOpen;                             // 0x14
};
struct Node_1413713F0
{
    Node_1413713F0* pNext;                 // 0x00
    unsigned long long nKey;                // 0x08
    Group_1413713F0* pGroup;               // 0x10
};
struct Iterator_141371730
{
    struct Node_1413713F0* pNode;             // 0x00
    void* pBucket;                          // 0x08
    void* pBucketsEnd;                      // 0x10
};
struct Map_141371730
{
    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);   // 0x0000000141371730
};
struct Listener_1413713F0
{
    virtual void Slot0();
    virtual void Unused();
};
struct Service_1413713F0
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Listener_1413713F0 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    bool bReady;                            // 0x68
    char unk0x69[7];
    Map_141371730 tMap;                     // 0x70

    Node_1413713F0* Find(unsigned long long nKey)
    {
        Iterator_141371730 tFound = tMap.sub_0000000141371730(nKey);
        return tFound.pNode;
    }
    Lock_1413713F0* GetLock() { return *reinterpret_cast<Lock_1413713F0**>(reinterpret_cast<char*>(this) + 0x28); }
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

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const char* pText) { return assign(pText, *pText ? strlen(pText) : 0); }
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct Base_1413713F0
{
    virtual void Slot0();   // 0x0000000140711E00
};
struct Request_1413713F0 : Base_1413713F0
{
    String_140035890 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nKey;                // 0x38
    ProtoString_1413B9650* pName;           // 0x40

    Request_1413713F0()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        nKey = 0;
        pName = g_0000000141DEAF58;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_1413713F0();   // 0x000000014140D8F0
    void Slot0() override;   // 0x000000014140D890
    void SetKey(unsigned long long n) { aHasBits[0] |= 1; nKey = n; }
    void SetName(const char* pText)
    {
        aHasBits[0] |= 2;
        if (pName == g_0000000141DEAF58)
            pName = reinterpret_cast<ProtoString_1413B9650*>(new String_140035890);
        *reinterpret_cast<String_140035890*>(pName) = pText;
    }
};
struct Bound_1413713F0
{
    Service_1413713F0* pService;           // 0x00
};
struct ImplBase_1413713F0
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_1413713F0 : ImplBase_1413713F0, Bound_1413713F0
{
    Impl_1413713F0(const Bound_1413713F0& t) : Bound_1413713F0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_1413713F0 : Callback_1413713F0
{
    Callback2_1413713F0(const Bound_1413713F0& t) { new (aWords) Impl_1413713F0(t); }
};

// Sends a text about the thing that a key names, when the table has it.
// 0x00000001413713F0
void sub_00000001413713F0(Service_1413713F0* pService, unsigned long long nKey, const char* pText)
{
    Guard_1413713F0 tGuard(pService->GetLock());
    if (!pText || !pService->bReady)
        return;
    if (!pService->Find(nKey))
        return;
    Request_1413713F0 tRequest;
    tRequest.SetKey(nKey);
    tRequest.SetName(pText);
    pService->tClient.sub_0000000141401DE0(&tRequest, reinterpret_cast<Payload_1413832F0&>(static_cast<Callback2_1413713F0&&>(Callback2_1413713F0(Bound_1413713F0{pService}))));
}

// iblis: std:c++17
#include <new>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
struct Heap_1412DE740 {};
inline void* operator new(size_t nSize, Heap_1412DE740) { return GetAllocator()->Allocate(nSize, 16); }

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    String_1400357E0& operator=(const String_1400357E0& t)
    {
        if (this != &t)
            assign(t.pData, t.nSize);
        return *this;
    }
    String_1400357E0& operator=(const char* pText) { return assign(pText, *pText ? strlen(pText) : 0); }
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct String_000000014005D040
{
    char a[0x28];

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
struct Handler_1412DE740
{
    virtual void Destroy(int nFlags);
};
// What to do with the answer: the name that was asked for.
struct Lambda_1412DE740
{
    String_1400357E0 tName;                 // 0x00

    Lambda_1412DE740(const String_1400357E0& t) : tName(t) {}
    Lambda_1412DE740(const Lambda_1412DE740& t) : tName(t.tName) {}
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711C50[];   // 0x0000000141711C50
struct CallableBase_1412DE740
{
    const void* pVtbl;                      // 0x00

    CallableBase_1412DE740() : pVtbl(g_000000014162B7F8) {}
};
struct Callable_1412DE740 : CallableBase_1412DE740
{
    String_000000014005D040 tName;          // 0x08

    Callable_1412DE740(Lambda_1412DE740&& t) : tName(reinterpret_cast<String_000000014005D040&&>(t.tName)) { pVtbl = g_0000000141711C50; }
};
inline void* AllocPayload_1412DE740(unsigned long long nSize, unsigned long long nAlign) { 
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*reinterpret_cast<void***>(pAllocator))[1];
    return pfnAlloc(pAllocator, nSize, 16);
 }
struct Payload_1412F4B00
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1412F4B00(Lambda_1412DE740&& t)
    {
        nTag = 1;
        void* pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Callable_1412DE740), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_1412DE740(static_cast<Lambda_1412DE740&&>(t));
    }
    ~Payload_1412F4B00()
    {
        Handler_1412DE740* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1412DE740*)(nTag & ~1ULL) : (Handler_1412DE740*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Client_141326950
{
    void sub_0000000141370C70(void* pTarget, Payload_1412F4B00& tHandler);   // 0x0000000141370C70

    char unk0x00[0x20];
};
struct Base_1412DE740
{
    virtual void Slot0();   // 0x00000001406A2100
};
struct Request_1412DE740 : Base_1412DE740
{
    struct Text
    {
        char* pData;                        // 0x00
        unsigned long long nSize;           // 0x08
        unsigned long long nCapacity;       // 0x10
        char aBuffer[16];                   // 0x18

        Text() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    } tUnknownFields;                       // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pName;           // 0x38

    Request_1412DE740()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pName = g_0000000141CFBD30;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_1412DE740();   // 0x000000014136FFE0
    void Slot0() override;   // 0x000000014136FF80
    void SetName(const String_1400357E0& t)
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141CFBD30)
            pName = reinterpret_cast<ProtoString_14132B2C0*>(new (Heap_1412DE740{}) String_1400357E0);
        *reinterpret_cast<String_1400357E0*>(pName) = t;
    }
};
inline Payload_1412F4B00 Make_1412DE740(Lambda_1412DE740 t) { return Payload_1412F4B00(static_cast<Lambda_1412DE740&&>(t)); }
struct Source_1412DE740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual const String_1400357E0& GetName();
};
struct Service_1412DE740
{
    char unk0x00[8];
    Client_141326950 tClient;               // 0x08
    Source_1412DE740* pSource;             // 0x28
};

// Asks the server about the name that the source gives.
// 0x00000001412DE740
void sub_00000001412DE740(Service_1412DE740* pService)
{
    Request_1412DE740 tRequest;
    String_1400357E0 tName(pService->pSource->GetName());
    tRequest.SetName(tName);
    pService->tClient.sub_0000000141370C70(&tRequest, const_cast<Payload_1412F4B00&>(static_cast<const Payload_1412F4B00&>(Make_1412DE740(Lambda_1412DE740(tName)))));
}

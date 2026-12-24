#include <new>
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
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
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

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
    String_1400357E0(const char* pText) { sub_000000014005CDB0(this, pText, *pText ? strlen(pText) : 0); }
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
struct Handler_141310310
{
    virtual void Destroy(int nFlags);
};
struct Payload_1412F4B00
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08
};
struct EmptyPayload_141310310 : Payload_1412F4B00
{
    EmptyPayload_141310310() : Payload_1412F4B00() { nTag = 1; }
    ~EmptyPayload_141310310()
    {
        Handler_141310310* p = (*(const unsigned char*)&nTag & 1) ? (Handler_141310310*)(nTag & ~1ULL) : (Handler_141310310*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Client_141326950
{
    void sub_000000014138A150(void* pTarget, Payload_1412F4B00& tHandler);   // 0x000000014138A150
};
struct Address_13463A0;
String_1400357E0* sub_00000001412BF6B0(Address_13463A0* pAddress, String_1400357E0* pOut);   // 0x00000001412BF6B0
struct Address_141310310
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34
};
struct Text_141310310
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    Text_141310310(Address_141310310& tAddress) { sub_00000001412BF6B0(reinterpret_cast<Address_13463A0*>(&tAddress), reinterpret_cast<String_1400357E0*>(this)); }
    ~Text_141310310()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Base_141310310
{
    virtual void Slot0();   // 0x00000001406A2100
};
struct Request_141310310 : Base_141310310
{
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pName;           // 0x38

    Request_141310310()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pName = g_0000000141CFBD30;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_141310310();   // 0x00000001413875E0
    void Slot0() override;   // 0x0000000141387580
    void SetName(const String_1400357E0& t)
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141CFBD30)
            pName = reinterpret_cast<ProtoString_14132B2C0*>(new String_1400357E0);
        *reinterpret_cast<String_1400357E0*>(pName) = t;
    }
};
struct Service_141310310
{
    char unk0x00[0x90];
    bool bReady;                            // 0x90
    char unk0x91[0xF];
    Client_141326950* pClient;              // 0xA0
};

// Tells the server about an address, when the service is ready.
// 0x0000000141310310
void sub_0000000141310310(Service_141310310* pService, Address_141310310 tAddress)
{
    if (!pService->bReady)
        return;
    if (pService->pClient)
    {
        Request_141310310 tRequest;
        tRequest.SetName(reinterpret_cast<const String_1400357E0&>(static_cast<const Text_141310310&>(Text_141310310(tAddress))));
        pService->pClient->sub_000000014138A150(&tRequest, const_cast<EmptyPayload_141310310&>(static_cast<const EmptyPayload_141310310&>(EmptyPayload_141310310())));
    }
}

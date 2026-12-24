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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890(const char* pText) { sub_000000014005CDA0(this, pText, *pText ? strlen(pText) : 0); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    String_140035890& operator=(const String_140035890& t)
    {
        if (this != &t)
            assign(t.pData, t.nSize);
        return *this;
    }
    String_140035890& operator=(const char* pText) { return assign(pText, *pText ? strlen(pText) : 0); }
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_14139F170
{
    virtual void Destroy(int nFlags);
};
struct Payload_1413832F0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08
};
struct EmptyPayload_14139F170 : Payload_1413832F0
{
    EmptyPayload_14139F170() : Payload_1413832F0() { nTag = 1; }
    ~EmptyPayload_14139F170()
    {
        Handler_14139F170* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14139F170*)(nTag & ~1ULL) : (Handler_14139F170*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Client_1413B4CD0
{
    void sub_0000000141418F70(void* pTarget, Payload_1413832F0& tHandler);   // 0x0000000141418F70
};
struct Address_13463A0;
String_140035890* sub_00000001413463A0(Address_13463A0* pAddress, String_140035890* pOut);   // 0x00000001413463A0
struct Address_14139F170
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34
};
struct Text_14139F170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    Text_14139F170(Address_14139F170& tAddress) { sub_00000001413463A0(reinterpret_cast<Address_13463A0*>(&tAddress), reinterpret_cast<String_140035890*>(this)); }
    ~Text_14139F170()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Base_14139F170
{
    virtual void Slot0();   // 0x0000000140711E00
};
struct Request_14139F170 : Base_14139F170
{
    String_140035890 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pName;           // 0x38

    Request_14139F170()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pName = g_0000000141DEAF58;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_14139F170();   // 0x0000000141416400
    void Slot0() override;   // 0x00000001414163A0
    void SetName(const String_140035890& t)
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141DEAF58)
            pName = reinterpret_cast<ProtoString_1413B9650*>(new String_140035890);
        *reinterpret_cast<String_140035890*>(pName) = t;
    }
};
struct Service_14139F170
{
    char unk0x00[0x90];
    bool bReady;                            // 0x90
    char unk0x91[0xF];
    Client_1413B4CD0* pClient;              // 0xA0
};

// Tells the server about an address, when the service is ready.
// 0x000000014139F170
void sub_000000014139F170(Service_14139F170* pService, Address_14139F170 tAddress)
{
    if (!pService->bReady)
        return;
    if (pService->pClient)
    {
        Request_14139F170 tRequest;
        tRequest.SetName(reinterpret_cast<const String_140035890&>(static_cast<const Text_14139F170&>(Text_14139F170(tAddress))));
        pService->pClient->sub_0000000141418F70(&tRequest, const_cast<EmptyPayload_14139F170&>(static_cast<const EmptyPayload_14139F170&>(EmptyPayload_14139F170())));
    }
}

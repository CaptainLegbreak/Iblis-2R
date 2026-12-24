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
struct Heap_14136D2B0 {};
inline void* operator new(size_t nSize, Heap_14136D2B0) { return GetAllocator()->Allocate(nSize, 16); }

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
struct String_000000014005D060
{
    char a[0x28];

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};
struct Handler_14136D2B0
{
    virtual void Destroy(int nFlags);
};
// What to do with the answer: the name that was asked for.
struct Lambda_14136D2B0
{
    String_140035890 tName;                 // 0x00

    Lambda_14136D2B0(const String_140035890& t) : tName(t) {}
    Lambda_14136D2B0(const Lambda_14136D2B0& t) : tName(t.tName) {}
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF030[];   // 0x00000001417FF030
struct CallableBase_14136D2B0
{
    const void* pVtbl;                      // 0x00

    CallableBase_14136D2B0() : pVtbl(g_0000000141717548) {}
};
struct Callable_14136D2B0 : CallableBase_14136D2B0
{
    String_000000014005D060 tName;          // 0x08

    Callable_14136D2B0(Lambda_14136D2B0&& t) : tName(reinterpret_cast<String_000000014005D060&&>(t.tName)) { pVtbl = g_00000001417FF030; }
};
inline void* AllocPayload_14136D2B0(unsigned long long nSize, unsigned long long nAlign) { 
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*reinterpret_cast<void***>(pAllocator))[1];
    return pfnAlloc(pAllocator, nSize, 16);
 }
struct Payload_1413832F0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1413832F0(Lambda_14136D2B0&& t)
    {
        nTag = 1;
        void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Callable_14136D2B0), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_14136D2B0(static_cast<Lambda_14136D2B0&&>(t));
    }
    ~Payload_1413832F0()
    {
        Handler_14136D2B0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14136D2B0*)(nTag & ~1ULL) : (Handler_14136D2B0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Client_1413B4CD0
{
    void sub_00000001413FFA70(void* pTarget, Payload_1413832F0& tHandler);   // 0x00000001413FFA70

    char unk0x00[0x20];
};
struct Base_14136D2B0
{
    virtual void Slot0();   // 0x0000000140711E00
};
struct Request_14136D2B0 : Base_14136D2B0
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
    ProtoString_1413B9650* pName;           // 0x38

    Request_14136D2B0()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pName = g_0000000141DEAF58;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Request_14136D2B0();   // 0x00000001413FEDE0
    void Slot0() override;   // 0x00000001413FED80
    void SetName(const String_140035890& t)
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141DEAF58)
            pName = reinterpret_cast<ProtoString_1413B9650*>(new (Heap_14136D2B0{}) String_140035890);
        *reinterpret_cast<String_140035890*>(pName) = t;
    }
};
inline Payload_1413832F0 Make_14136D2B0(Lambda_14136D2B0 t) { return Payload_1413832F0(static_cast<Lambda_14136D2B0&&>(t)); }
struct Source_14136D2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual const String_140035890& GetName();
};
struct Service_14136D2B0
{
    char unk0x00[8];
    Client_1413B4CD0 tClient;               // 0x08
    Source_14136D2B0* pSource;             // 0x28
};

// Asks the server about the name that the source gives.
// 0x000000014136D2B0
void sub_000000014136D2B0(Service_14136D2B0* pService)
{
    Request_14136D2B0 tRequest;
    String_140035890 tName(pService->pSource->GetName());
    tRequest.SetName(tName);
    pService->tClient.sub_00000001413FFA70(&tRequest, const_cast<Payload_1413832F0&>(static_cast<const Payload_1413832F0&>(Make_14136D2B0(Lambda_14136D2B0(tName)))));
}

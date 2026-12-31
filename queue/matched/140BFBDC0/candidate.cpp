#include <atomic>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct NoInit_140BFBDC0 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_140BFBDC0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_140BFBDC0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_140BFBDC0(const String_140BFBDC0& tOther);
    explicit String_140BFBDC0(NoInit_140BFBDC0) {}
    ~String_140BFBDC0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// google::protobuf::MessageLite
class MessageLite_140BFBDC0
{
public:
    MessageLite_140BFBDC0() {}
    ~MessageLite_140BFBDC0() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_140BFBDC0 GetTypeName() const = 0;
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Array_1406B4820
{
    void* pData;                            // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    Array_1406B4820() : pData(nullptr), nSize(0), nAllocated(0) {}
};
struct RepeatedField_140BFBDC0 : Array_1406B4820
{
    int nReserved;                          // 0x10
    RepeatedField_140BFBDC0() : nReserved(0) {}
};

// The generated message of the presence service, here empty.
class Message_14134D410 : public MessageLite_140BFBDC0   // vtable 0x000000014171A328
{
public:
    Message_14134D410() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString38 = g_0000000141CFBD30;
        pString40 = g_0000000141CFBD30;
        n48 = 0;
        n4C = 0;
        pString50 = g_0000000141CFBD30;
        n58 = 0;
        n5C = 0;
        n78 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_14134D410();   // 0x000000014134D410
    void* Destroy(unsigned int nFlags) override;   // 0x000000014134D3B0
    String_140BFBDC0 GetTypeName() const override;   // 0x000000014134E600

    String_140BFBDC0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_14132B2C0* pString38;       // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    ProtoString_14132B2C0* pString50;       // 0x50
    int n58;                                // 0x58
    int n5C;                                // 0x5C
    RepeatedField_140BFBDC0 tArray;         // 0x60
    int n78;                                // 0x78
};

struct Error_140BFBDC0
{
    unsigned int nCode;                     // 0x00
    unsigned int nDetail;                   // 0x04

    Error_140BFBDC0() : nCode(0), nDetail(0) {}
};
inline bool IsOk(Error_140BFBDC0 tError) { return tError.nCode == 0 && tError.nDetail == 0; }
inline unsigned long long Pack(Error_140BFBDC0 tError) { return (unsigned long long)tError.nCode << 32 | tError.nDetail; }
struct Client_140BFBDC0;
void sub_0000000140BFB580(Client_140BFBDC0* pClient, unsigned long long nError, const char* szText, const Message_14134D410& tDetail);   // 0x0000000140BFB580

struct Count_140BFBDC0
{
    void* p0;                               // 0x00
    std::atomic<int> nUses;                 // 0x08
};
struct Weak_140BFBDC0
{
    void* pObject;                          // 0x00
    Count_140BFBDC0* pCount;                // 0x08

    bool Expired() const { return pCount ? pCount->nUses == 0 : true; }
};

// Answer of the service to the request for a game's details; the one who asked may be gone by then.
struct Handler_140BFBDC0
{
    void* p0;                               // 0x00
    Weak_140BFBDC0 tAlive;                  // 0x08
    Client_140BFBDC0* pClient;              // 0x18

    void OnDetail(Error_140BFBDC0 tError, const Message_14134D410& tDetail) const
    {
        if (!tAlive.Expired())
            Finish(tError, tDetail);
    }
    void Finish(Error_140BFBDC0 tError, const Message_14134D410& tDetail) const
    {
        if (!IsOk(tError))
        {
            Client_140BFBDC0* const pTo = pClient;
            Send(pTo, tError, "[INTERNAL] GameDetail - RPC error", Message_14134D410());
            return;
        }
        Send(pClient, Error_140BFBDC0(), nullptr, tDetail);
    }
    static void Send(Client_140BFBDC0* pClient, Error_140BFBDC0 tError, const char* szText, const Message_14134D410& tDetail)
    {
        sub_0000000140BFB580(pClient, Pack(tError), szText, tDetail);
    }
};

// 0x0000000140BFBDC0
void sub_0000000140BFBDC0(const Handler_140BFBDC0* pHandler, const Error_140BFBDC0& tError, const Message_14134D410& tDetail)
{
    pHandler->OnDetail(tError, tDetail);
}

extern const char g_000000014171A2C8[];   // 0x000000014171A2C8

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_141350690
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141350690()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141350690
{
    const void* pVtbl;

    Base_141350690() { pVtbl = g_000000014171A2C8; }
};

struct Object_141350690 : Base_141350690
{
    String_141350690 tName;                 // 0x08
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    int nUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    int nUnk60;   // 0x60

    Object_141350690();
};

// 0x0000000141350690
Object_141350690::Object_141350690()
    : pUnk38(nullptr), pUnk40(nullptr), nUnk48(0), pUnk50(nullptr), pUnk58(nullptr), nUnk60(0)
{
    ::google::protobuf::internal::GetEmptyString();
    pUnk30 = nullptr;
}

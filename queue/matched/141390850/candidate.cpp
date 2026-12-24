extern const char g_0000000141723518[];   // 0x0000000141723518
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Base_141390850
{
    const void* pVtbl;              // 0x00
    explicit Base_141390850(const void* p) : pVtbl(p) {}
};

struct String_141390850
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141390850()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Repeated_141390850
{
    void* pData;
    void* pArena;
    int nSize;

    Repeated_141390850()
    {
        pData = 0;
        pArena = 0;
        nSize = 0;
    }
};

struct Message_141390850 : Base_141390850
{
    String_141390850 tName;         // 0x08
    long long nValue;               // 0x30
    Repeated_141390850 a;           // 0x38
    Repeated_141390850 b;           // 0x50
    Repeated_141390850 c;           // 0x68
    Repeated_141390850 d;           // 0x80

    Message_141390850();
};

// 0x0000000141390850
Message_141390850::Message_141390850()
    : Base_141390850(g_0000000141723518)
{
    ::google::protobuf::internal::GetEmptyString();
    nValue = 0;
}

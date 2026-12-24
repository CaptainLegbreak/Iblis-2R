extern const char g_00000001418103D8[];   // 0x00000001418103D8
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Base_14141F670
{
    const void* pVtbl;              // 0x00
    explicit Base_14141F670(const void* p) : pVtbl(p) {}
};

struct String_14141F670
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_14141F670()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Repeated_14141F670
{
    void* pData;
    void* pArena;
    int nSize;

    Repeated_14141F670()
    {
        pData = 0;
        pArena = 0;
        nSize = 0;
    }
};

struct Message_14141F670 : Base_14141F670
{
    String_14141F670 tName;         // 0x08
    long long nValue;               // 0x30
    Repeated_14141F670 a;           // 0x38
    Repeated_14141F670 b;           // 0x50
    Repeated_14141F670 c;           // 0x68
    Repeated_14141F670 d;           // 0x80

    Message_14141F670();
};

// 0x000000014141F670
Message_14141F670::Message_14141F670()
    : Base_14141F670(g_00000001418103D8)
{
    ::google::protobuf::internal::GetEmptyString();
    nValue = 0;
}

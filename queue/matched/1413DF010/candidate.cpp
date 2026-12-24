extern const char g_00000001418072F0[];   // 0x00000001418072F0

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_1413DF010
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413DF010()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413DF010
{
    const void* pVtbl;

    Base_1413DF010() { pVtbl = g_00000001418072F0; }
};

struct Object_1413DF010 : Base_1413DF010
{
    String_1413DF010 tName;                 // 0x08
    void* pUnk30;   // 0x30
    void* pUnk38;   // 0x38
    void* pUnk40;   // 0x40
    int nUnk48;   // 0x48
    void* pUnk50;   // 0x50
    void* pUnk58;   // 0x58
    int nUnk60;   // 0x60

    Object_1413DF010();
};

// 0x00000001413DF010
Object_1413DF010::Object_1413DF010()
    : pUnk38(nullptr), pUnk40(nullptr), nUnk48(0), pUnk50(nullptr), pUnk58(nullptr), nUnk60(0)
{
    ::google::protobuf::internal::GetEmptyString();
    pUnk30 = nullptr;
}

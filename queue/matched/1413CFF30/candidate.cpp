// A constructor: an empty name string, three cleared fields, a registration call, then one more cleared field.
extern const char g_0000000141806920[];   // 0x0000000141806920

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct String_1413CFF30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_1413CFF30()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_1413CFF30
{
    const void* pVtbl;

    Base_1413CFF30() { pVtbl = g_0000000141806920; }
};

struct Object_1413CFF30 : Base_1413CFF30
{
    String_1413CFF30 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    int nUnk48;                             // 0x48

    Object_1413CFF30();
};

// 0x00000001413CFF30
Object_1413CFF30::Object_1413CFF30()
    : pUnk38(nullptr), pUnk40(nullptr), nUnk48(0)
{
    ::google::protobuf::internal::GetEmptyString();
    pUnk30 = nullptr;
}

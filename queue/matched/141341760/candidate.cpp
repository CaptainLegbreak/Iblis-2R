// A constructor: an empty name string, three cleared fields, a registration call, then one more cleared field.
extern const char g_00000001417196C0[];   // 0x00000001417196C0

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct String_141341760
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141341760()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141341760
{
    const void* pVtbl;

    Base_141341760() { pVtbl = g_00000001417196C0; }
};

struct Object_141341760 : Base_141341760
{
    String_141341760 tName;                 // 0x08
    void* pUnk30;                           // 0x30
    void* pUnk38;                           // 0x38
    void* pUnk40;                           // 0x40
    int nUnk48;                             // 0x48

    Object_141341760();
};

// 0x0000000141341760
Object_141341760::Object_141341760()
    : pUnk38(nullptr), pUnk40(nullptr), nUnk48(0)
{
    ::google::protobuf::internal::GetEmptyString();
    pUnk30 = nullptr;
}

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_14133A360
{
    char pad00[0x30];
    void* pValue30;     // +0x30
    void* pText38;      // +0x38
    void* pValue40;     // +0x40
    void* pText48;      // +0x48
    void* pValue50;     // +0x50
    void* pText58;      // +0x58
    int nValue60;       // +0x60
    bool bValue64;      // +0x64
    char pad65[0x1B];
    void* pText80;      // +0x80
    void* pText88;      // +0x88
    void* pText90;      // +0x90
    void* pText98;      // +0x98

    void SharedCtor();
};

// 0x000000014133A360
void Message_14133A360::SharedCtor()
{
    ::google::protobuf::internal::GetEmptyString();
    void* pEmpty = (void*)g_0000000141CFBD30;
    pValue30 = nullptr;
    pText38 = pEmpty;
    pValue40 = nullptr;
    pValue50 = nullptr;
    pText48 = pEmpty;
    pText58 = pEmpty;
    nValue60 = 0;
    bValue64 = false;
    pText80 = pEmpty;
    pText88 = pEmpty;
    pText90 = pEmpty;
    pText98 = pEmpty;
}

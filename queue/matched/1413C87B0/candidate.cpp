struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_1413C87B0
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

// 0x00000001413C87B0
void Message_1413C87B0::SharedCtor()
{
    ::google::protobuf::internal::GetEmptyString();
    void* pEmpty = (void*)g_0000000141DEAF58;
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

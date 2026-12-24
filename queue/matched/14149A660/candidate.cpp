struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Message_14149A660
{
    char aHeader[0x30];
    long long n30;                      // 0x30
    ProtoString_14132B2C0* p38;         // 0x38
    ProtoString_14132B2C0* p40;         // 0x40
    ProtoString_14132B2C0* p48;         // 0x48
    long long n50;                      // 0x50
    long long n58;                      // 0x58
    long long a60[11];                  // 0x60
};

// Message shared constructor: shared defaults initialised, then the strings set to the default and the rest cleared.
// 0x000000014149A660
void sub_000000014149A660(Message_14149A660* pObject)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
    pObject->n30 = 0;
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->p48 = pDefault;
    pObject->n58 = 0;
    pObject->n50 = 0;
    pObject->a60[0] = 0;
    pObject->a60[1] = 0;
    pObject->a60[2] = 0;
    pObject->a60[3] = 0;
    pObject->a60[4] = 0;
    pObject->a60[5] = 0;
    pObject->a60[6] = 0;
    pObject->a60[7] = 0;
    pObject->a60[8] = 0;
    pObject->a60[9] = 0;
    pObject->a60[10] = 0;
}

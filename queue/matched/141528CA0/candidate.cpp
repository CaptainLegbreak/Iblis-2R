struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Message_141528CA0
{
    char aHeader[0x30];
    long long n30;                      // 0x30
    ProtoString_1413B9650* p38;         // 0x38
    ProtoString_1413B9650* p40;         // 0x40
    ProtoString_1413B9650* p48;         // 0x48
    long long n50;                      // 0x50
    long long n58;                      // 0x58
    long long a60[11];                  // 0x60
};

// Message shared constructor: shared defaults initialised, then the strings set to the default and the rest cleared.
// 0x0000000141528CA0
void sub_0000000141528CA0(Message_141528CA0* pObject)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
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

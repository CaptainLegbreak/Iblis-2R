extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014180BAB8[];   // 0x000000014180BAB8
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString1414078A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct Message_1414078A0
{
    const void* pVTable;                    // 0x00
    InlineString1414078A0 Name;             // 0x08
    long long n30;                          // 0x30
    long long n38;                          // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    long long n48;                          // 0x48
    long long n50;                          // 0x50
    long long n58;                          // 0x58
    int n60;                                // 0x60
    int pad64;                              // 0x64
    ProtoString_1413B9650* p68;             // 0x68
    bool b70;                               // 0x70
    bool b71;                               // 0x71
    int n74;                                // 0x74
    ProtoString_1413B9650* p78;             // 0x78
    int n80;                                // 0x80
};

// Message constructor: an empty inline name and cleared fields, then the shared defaults are initialised and the
// remaining fields cleared or set to the default string.
// 0x00000001414078A0
void* sub_00000001414078A0(Message_1414078A0* pObject)
{
    pObject->pVTable = (const void*)g_000000014180BAB8;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n50 = 0;
    pObject->n58 = 0;
    pObject->n60 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p40 = pDefault;
    pObject->p68 = pDefault;
    pObject->p78 = pDefault;
    pObject->n38 = 0;
    pObject->n48 = 0;
    pObject->b70 = false;
    pObject->b71 = false;
    pObject->n74 = 0;
    pObject->n80 = 0;
    return pObject;
}

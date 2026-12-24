// A protobuf-style message constructor: an empty name string, cleared fields, a registration call, then the
// default-string pointers.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern const char g_0000000141805308[];   // 0x0000000141805308
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct InlineString1413B8410
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message_1413B8410
{
    const void* pVTable;
    InlineString1413B8410 Name;   // 0x08
    long long n30;   // 0x30
    ProtoString_1413B9650* p38;   // 0x38
    ProtoString_1413B9650* p40;   // 0x40
    ProtoString_1413B9650* p48;   // 0x48
    long long n50;   // 0x50
    ProtoString_1413B9650* p58;   // 0x58
    long long n60;   // 0x60
    long long n68;   // 0x68
    int n70;   // 0x70
    int unk0x74;
    long long n78;   // 0x78
    long long n80;   // 0x80
    int n88;   // 0x88
};

// 0x00000001413B8410
void* sub_00000001413B8410(Message_1413B8410* pObject)
{
    pObject->pVTable = (const void*)g_0000000141805308;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.nSize = 0;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    pObject->n60 = 0;
    pObject->n68 = 0;
    pObject->n70 = 0;
    pObject->n78 = 0;
    pObject->n80 = 0;
    pObject->n88 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->p48 = pDefault;
    pObject->p58 = pDefault;
    pObject->n50 = 0;
    return pObject;
}

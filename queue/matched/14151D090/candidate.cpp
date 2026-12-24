extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern void* g_0000000141820E88[];   // 0x0000000141820E88
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs returns ProtoString pointer, discarded here
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct InlineString14151D090
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct D2Message14151D090Strc
{
    const void* pVTable;
    InlineString14151D090 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_1413B9650* p38;             // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    ProtoString_1413B9650* p50;             // 0x50
    long long n58;                          // 0x58
    long long n60;                          // 0x60
    ProtoString_1413B9650* p68;             // 0x68
    long long n70;                          // 0x70
    long long n78;                          // 0x78
};

// 0x000000014151D090
void* sub_000000014151D090(D2Message14151D090Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141820E88;
    pObject->Name.nSize = 0;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->p40 = pDefault;
    pObject->p48 = pDefault;
    pObject->p50 = pDefault;
    pObject->p68 = pDefault;
    pObject->n58 = 0;
    pObject->n60 = 0;
    pObject->n70 = 0;
    pObject->n78 = 0;
    return pObject;
}

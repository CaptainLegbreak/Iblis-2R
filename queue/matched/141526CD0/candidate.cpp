extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141821668[];   // 0x0000000141821668
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString141526CD0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message141526CD0Strc
{
    const void* pVTable;                    // 0x00
    InlineString141526CD0 Name;             // 0x08
    long long n30;                          // 0x30
    ProtoString_1413B9650* p38;             // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    long long n50;                          // 0x50
    long long n58;                          // 0x58
    long long n60;                          // 0x60
    long long n68;                          // 0x68
    long long n70;                          // 0x70
    long long n78;                          // 0x78
    long long n80;                          // 0x80
};

// Message constructor: empty inline name, shared defaults initialised, then its three strings set to the default string and the other fields cleared.
// 0x0000000141526CD0
void* sub_0000000141526CD0(D2Message141526CD0Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141821668;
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
    pObject->n58 = 0;
    pObject->n50 = 0;
    pObject->n60 = 0;
    pObject->n68 = 0;
    pObject->n70 = 0;
    pObject->n78 = 0;
    pObject->n80 = 0;
    return pObject;
}

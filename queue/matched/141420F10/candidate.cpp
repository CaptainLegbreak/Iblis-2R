extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014180A138[];   // 0x14180A138
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct InlineString141420F10
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message141420F10Strc
{
    const void* pVTable;
    InlineString141420F10 Name;
    long long n30;
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
};

// 0x141420F10
void* sub_000000014141420F10(D2Message141420F10Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_000000014180A138;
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
    return pObject;
}

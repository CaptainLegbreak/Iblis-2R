struct ProtoString_14132B2C0;
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_000000014171B938[];   // 0x000000014171B938
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
inline const ProtoString_14132B2C0& GetEmptyStringAlreadyInited() { return *g_0000000141CFBD30; }
struct InlineString14137EA10
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message14140D830Strc
{
    const void* pVTable;
    InlineString14137EA10 Name;
    int n30[2];
    ProtoString_14132B2C0* n38;
    ProtoString_14132B2C0* p40;
};

// Message constructor: empty inline name, shared defaults initialised, then its fields cleared or set to the default string.
// 0x000000014135BD00
void* sub_000000014135BD00(D2Message14140D830Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_000000014171B938;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    ::google::protobuf::internal::GetEmptyString();
    for (int i = 0; i < 2; ++i)
        pObject->n30[i] = 0;
    pObject->n38 = g_0000000141CFBD30;
    pObject->p40 = g_0000000141CFBD30;
    return pObject;
}

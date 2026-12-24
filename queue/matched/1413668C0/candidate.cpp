extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern char g_000000014171CD58[];   // 0x000000014171CD58
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// Small string with its characters stored inline until they outgrow 15 bytes.
struct SmallString_1413668C0
{
    char* pData;                  // 0x08
    unsigned long long nSize;     // 0x10
    unsigned long long nCapacity; // 0x18, top bit marks inline storage
    char aInline[16];             // 0x20
};

struct sub_00000001413668C0_Msg
{
    const void* pVtbl;                     // 0x00
    SmallString_1413668C0 tName;           // 0x08
    unsigned aHasBits[1];                  // 0x30
    int nCachedSize;                       // 0x34
    ProtoString_14132B2C0* pA;             // 0x38
    void* p40;                             // 0x40
    void* p48;                             // 0x48
    int n50;                               // 0x50
    long long n58;                         // 0x58
    ProtoString_14132B2C0* pB;             // 0x60
};

// 0x00000001413668C0
sub_00000001413668C0_Msg* sub_00000001413668C0(sub_00000001413668C0_Msg* m)
{
    m->pVtbl = g_000000014171CD58;
    m->tName.nSize = 0;
    m->tName.pData = m->tName.aInline;
    m->tName.nCapacity = 0x800000000000000Full;
    m->tName.aInline[0] = 0;
    m->p40 = 0;
    m->p48 = 0;
    m->n50 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    m->nCachedSize = 0;
    m->pA = pEmpty;
    m->pB = pEmpty;
    m->n58 = 1;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}

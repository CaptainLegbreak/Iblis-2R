extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Message_1411E8CE0
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    char unk0x30[0x48 - 0x30];
    int n48;                                // 0x48
    bool b4C;                               // 0x4C
    void* p50;                              // 0x50
    char unk0x58[0x70 - 0x58];
    ProtoString_14132B2C0* pString70;                        // 0x70
    char unk0x78[0xA8 - 0x78];
    void* pA8;                              // 0xA8
    ProtoString_14132B2C0* pStringB0;                        // 0xB0
    ProtoString_14132B2C0* pStringB8;                        // 0xB8
    ProtoString_14132B2C0* pStringC0;                        // 0xC0
    int nC8;                                // 0xC8
};

// Shared constructor: makes sure the empty string exists, points the string fields at it and clears the rest.
// 0x00000001411E8CE0
void sub_00000001411E8CE0(Message_1411E8CE0* pThis)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pThis->nCachedSize = 0;
    pThis->n18 = 0;
    pThis->n1C = 0;
    pThis->p28 = nullptr;
    pThis->p20 = nullptr;
    pThis->n48 = 0;
    pThis->p50 = nullptr;
    pThis->b4C = false;
    pThis->pString70 = pEmpty;
    pThis->pA8 = nullptr;
    pThis->pStringB0 = pEmpty;
    pThis->pStringB8 = pEmpty;
    pThis->pStringC0 = pEmpty;
    pThis->nC8 = 0;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
}

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Message_14126D680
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
    ProtoString_1413B9650* pString70;                        // 0x70
    char unk0x78[0xA8 - 0x78];
    void* pA8;                              // 0xA8
    ProtoString_1413B9650* pStringB0;                        // 0xB0
    ProtoString_1413B9650* pStringB8;                        // 0xB8
    ProtoString_1413B9650* pStringC0;                        // 0xC0
    int nC8;                                // 0xC8
};

// Shared constructor: makes sure the empty string exists, points the string fields at it and clears the rest.
// 0x000000014126D680
void sub_000000014126D680(Message_14126D680* pThis)
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

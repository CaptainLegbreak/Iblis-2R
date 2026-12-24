// 0x0000000141133000: arena constructor of a generated message: vtable, metadata, defaults for the
// string fields, zeroed scalars, then the arena registration.

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416E4408[];   // 0x00000001416E4408
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Message_141133000
{
    void MergeFrom(const Message_141133000& from);   // 0x00000001411342C0
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    ProtoString_14132B2C0* pA;              // 0x28
    ProtoString_14132B2C0* pB;              // 0x30
    ProtoString_14132B2C0* pC;              // 0x38
    int n40;                                // 0x40
    bool b44;                               // 0x44
    void* p48;                              // 0x48
    ProtoString_14132B2C0* pD;              // 0x50
    ProtoString_14132B2C0* pE;              // 0x58
};


// 0x0000000141133000
Message_141133000* sub_0000000141133000(Message_141133000* pThis, void* pArena)
{
    pThis->pVtbl = g_00000001416E4408;
    pThis->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pThis->nCachedSize = 0;
    pThis->pA = pEmpty;
    pThis->pB = pEmpty;
    pThis->pC = pEmpty;
    pThis->pD = pEmpty;
    pThis->pE = pEmpty;
    pThis->p18 = 0;
    pThis->p20 = 0;
    pThis->n40 = 0;
    pThis->p48 = 0;
    pThis->b44 = false;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->MergeFrom(*(const Message_141133000*)pArena);
    return pThis;
}

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern void* g_00000001416E18B0[];   // 0x00000001416E18B0
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Repeated_141120BB0
{
    void* pArena;                           // 0x00
    void* pRep;                             // 0x08
    int nSize;                              // 0x10
};

struct Message_141120BB0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    ProtoString_14132B2C0* pName;           // 0x28
    Repeated_141120BB0 aLists[3];           // 0x30
    void* p78;                              // 0x78
    int nKind;                              // 0x80
    int n84;                                // 0x84
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    int nValue;                             // 0x90
};

// Message constructor: clears the three repeated fields, registers the default instance, then sets the field defaults.
// 0x0000000141120BB0
Message_141120BB0* sub_0000000141120BB0(Message_141120BB0* pThis)
{
    pThis->pVtbl = g_00000001416E18B0;
    pThis->pMetadata = nullptr;
    for (int i = 0; i < 3; ++i)
    {
        pThis->aLists[i].pArena = nullptr;
        pThis->aLists[i].pRep = nullptr;
        pThis->aLists[i].nSize = 0;
    }
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pThis->nCachedSize = 0;
    pThis->pName = pEmpty;
    pThis->p18 = nullptr;
    pThis->p20 = nullptr;
    pThis->nKind = 1;
    pThis->p78 = nullptr;
    pThis->nValue = 0;
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    return pThis;
}

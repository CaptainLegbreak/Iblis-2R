struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_0000000141724318[];   // 0x0000000141724318
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

struct Message_14139B940
{
    void** pVTable;                         // 0x00
    char* pText;                            // 0x08
    unsigned long long nTextSize;           // 0x10
    unsigned long long nTextCapacity;       // 0x18
    char aTextInline[0x10];                 // 0x20
    void* p30;                              // 0x30
    ProtoString_14132B2C0* aStrings[7];     // 0x38
    int n70;                                // 0x70
};

// Constructs the message: vtable, an empty text, then every string field at the shared empty string.
// 0x000000014139B940
Message_14139B940* sub_000000014139B940(Message_14139B940* pThis)
{
    pThis->nTextSize = 0;
    pThis->pVTable = g_0000000141724318;
    pThis->pText = pThis->aTextInline;
    pThis->nTextCapacity = 0x800000000000000F;
    pThis->pText[0] = '\0';
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    pThis->p30 = nullptr;
    for (int i = 0; i < 7; ++i)
        pThis->aStrings[i] = pEmpty;
    pThis->n70 = 0;
    return pThis;
}

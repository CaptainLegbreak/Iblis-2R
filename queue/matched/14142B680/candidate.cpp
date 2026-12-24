struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001418112D8[];   // 0x00000001418112D8
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Message_14142B680
{
    void** pVTable;                         // 0x00
    char* pText;                            // 0x08
    unsigned long long nTextSize;           // 0x10
    unsigned long long nTextCapacity;       // 0x18
    char aTextInline[0x10];                 // 0x20
    void* p30;                              // 0x30
    ProtoString_1413B9650* aStrings[7];     // 0x38
    int n70;                                // 0x70
};

// Constructs the message: vtable, an empty text, then every string field at the shared empty string.
// 0x000000014142B680
Message_14142B680* sub_000000014142B680(Message_14142B680* pThis)
{
    pThis->nTextSize = 0;
    pThis->pVTable = g_00000001418112D8;
    pThis->pText = pThis->aTextInline;
    pThis->nTextCapacity = 0x800000000000000F;
    pThis->pText[0] = '\0';
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pThis->p30 = nullptr;
    for (int i = 0; i < 7; ++i)
        pThis->aStrings[i] = pEmpty;
    pThis->n70 = 0;
    return pThis;
}

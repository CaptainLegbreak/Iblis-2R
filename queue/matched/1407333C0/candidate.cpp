#include <cstring>

struct ProtoString_1413B9650;
// file-local: the link knew that no pointer reaches it
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Msg_0000000140733420
{
    void* pVtbl;                            // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    char aUnk20[0x10];
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    char aUnk48[0x20];
    bool b68, b69, b6A, b6B;                              // 0x68
    int n6C;                                // 0x6C
    int n70;                                // 0x70
    int n74;                                // 0x74
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    int n90;                                // 0x90
};

// SharedCtor of a protobuf message: every member cleared, the has-bits last.
// 0x00000001407333C0
void sub_00000001407333C0(Msg_0000000140733420* pThis)
{
    ::google::protobuf::internal::GetEmptyString();
    pThis->nCachedSize = 0;
    pThis->n18 = 0;
    pThis->n1C = 0;
    pThis->p30 = 0;
    pThis->p38 = g_0000000141DEAF58;
    pThis->p40 = 0;
    pThis->b68 = 0;
    pThis->b69 = 0;
    pThis->b6A = 0;
    pThis->b6B = 0;
    pThis->n6C = 0;
    pThis->n70 = 0;
    pThis->n74 = 0;
    pThis->p78 = 0;
    pThis->p80 = 0;
    pThis->p88 = 0;
    pThis->n90 = 0;
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
}

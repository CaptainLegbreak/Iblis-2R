// 0x00000001411B76C0: arena constructor of a generated message: vtable, metadata, defaults for the
// string fields, zeroed scalars, then the arena registration.

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417D1BC0[];   // 0x00000001417D1BC0
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Message_1411B76C0
{
    void MergeFrom(const Message_1411B76C0& from);   // 0x00000001411B8980
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    ProtoString_1413B9650* pA;              // 0x28
    ProtoString_1413B9650* pB;              // 0x30
    ProtoString_1413B9650* pC;              // 0x38
    int n40;                                // 0x40
    bool b44;                               // 0x44
    void* p48;                              // 0x48
    ProtoString_1413B9650* pD;              // 0x50
    ProtoString_1413B9650* pE;              // 0x58
};


// 0x00000001411B76C0
Message_1411B76C0* sub_00000001411B76C0(Message_1411B76C0* pThis, void* pArena)
{
    pThis->pVtbl = g_00000001417D1BC0;
    pThis->pMetadata = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
    pThis->MergeFrom(*(const Message_1411B76C0*)pArena);
    return pThis;
}

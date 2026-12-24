extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417F3908[];   // 0x00000001417F3908
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

struct Message_1412B3330
{
    void** pVtbl;   // 0x00
    void* pMetadata;   // 0x08
    unsigned aHasBits[1];   // 0x10
    int nCachedSize;   // 0x14
    ProtoString_1413B9650* pName;   // 0x18
    void* p20;   // 0x20
    void* p28;   // 0x28
    int n30;   // 0x30
    int n34;   // 0x34
    void* p38;   // 0x38
    void* p40;   // 0x40
    int n48;   // 0x48
    int n4C;   // 0x4C
    short n50;   // 0x50
    char _unk0x52[6];   // 0x52
    void* p58;   // 0x58
    void* p60;   // 0x60
    void* p68;   // 0x68
    void* p70;   // 0x70
    void* p78;   // 0x78
    int n80;   // 0x80
    int n84;   // 0x84
};

// 0x00000001412B3330
Message_1412B3330* sub_00000001412B3330(Message_1412B3330* m)
{
    m->pVtbl = g_00000001417F3908;
    m->pMetadata = 0;
    m->p20 = 0;
    m->p28 = 0;
    m->n30 = 0;
    m->p38 = 0;
    m->p40 = 0;
    m->p58 = 0;
    m->p60 = 0;
    m->p70 = 0;
    m->p78 = 0;
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    m->nCachedSize = 0;
    m->pName = pEmpty;
    m->n4C = 0;
    m->n50 = 0;
    m->n84 = 0;
    memset(m->aHasBits, 0, sizeof(m->aHasBits));
    return m;
}

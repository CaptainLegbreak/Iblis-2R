// A generated message's constructor: cleared metadata and repeated fields, a registration call, then the two
// string fields pointed at the shared empty string, the cleared fields and a default of 1.
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417F4E08[];   // 0x00000001417F4E08

void sub_0000000140713320();   // 0x0000000140713320

struct Base_1412B9ED0
{
    const void* pVtbl;

    Base_1412B9ED0() { pVtbl = g_00000001417F4E08; }
};

struct Object_1412B9ED0 : Base_1412B9ED0
{
    void* pMetadata;                        // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
    ProtoString_1413B9650* pString20;       // 0x20
    void* pUnk28;                           // 0x28
    void* pUnk30;                           // 0x30
    int nUnk38;                             // 0x38
    void* pUnk40;                           // 0x40
    void* pUnk48;                           // 0x48
    int nUnk50;                             // 0x50
    ProtoString_1413B9650* pString58;       // 0x58
    int nUnk60;                             // 0x60

    Object_1412B9ED0();
};

// 0x00000001412B9ED0
Object_1412B9ED0::Object_1412B9ED0()
    : pMetadata(nullptr), pUnk28(nullptr), pUnk30(nullptr), nUnk38(0), pUnk40(nullptr), pUnk48(nullptr), nUnk50(0)
{
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pString58 = pEmpty;
    pString20 = pEmpty;
    pUnk10 = nullptr;
    pUnk18 = nullptr;
    nUnk60 = 1;
}

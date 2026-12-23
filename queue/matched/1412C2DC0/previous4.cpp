// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_00000001412C2E70
{
    virtual ~Deletable_00000001412C2E70();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_00000001412C2E70* g_0000000141E10590;   // 0x0000000141E10590
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412C2E70* g_0000000141E10580;   // 0x0000000141E10580
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_00000001412C2E70* g_0000000141E10588;   // 0x0000000141E10588
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* UnsignedIntRange_descriptor_;   // 0x0000000141F67F18
extern void* SignedIntRange_descriptor_;   // 0x0000000141F67F30
extern void* FloatRange_descriptor_;   // 0x0000000141F67F20

void sub_00000001412C2D30(void* p1, void* p2);   // 0x00000001412C2D30
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();   // 0x00000001412C2F10
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412C2DC0
void* sub_00000001412C2DC0(void* p1, void* p2)
{
    sub_00000001412C2D30(p1, p2);
    Deletable_00000001412C2E70* pFirst = g_0000000141E10590;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        pFirst = g_0000000141E10590;
    }
    void* pFirstName = UnsignedIntRange_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_00000001412C2E70* pSecond = g_0000000141E10580;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        pSecond = g_0000000141E10580;
    }
    void* pSecondName = SignedIntRange_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_00000001412C2E70* pThird = g_0000000141E10588;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2frange_2eproto();
        pThird = g_0000000141E10588;
    }
    void* pThirdName = FloatRange_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}

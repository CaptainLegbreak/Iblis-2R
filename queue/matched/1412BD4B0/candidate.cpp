// 0x00000001412BD4B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E10558;   // 0x0000000141E10558
extern Deletable_0000000140714120* g_0000000141E10540;   // 0x0000000141E10540
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSServiceOptions_descriptor_;   // 0x0000000141F67E98
extern const ::google::protobuf::Descriptor* SDKServiceOptions_descriptor_;   // 0x0000000141F67EA8

void sub_00000001412BD420(void* p1, void* p2);   // 0x00000001412BD420
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();   // 0x00000001412BD610
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412BD4B0
void* sub_00000001412BD4B0(void* p1, void* p2)
{
    sub_00000001412BD420(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E10558;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
        pFirst = g_0000000141E10558;
    }
    void* pFirstName = (void*)BGSServiceOptions_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E10540;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();
        pSecond = g_0000000141E10540;
    }
    void* pSecondName = (void*)SDKServiceOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

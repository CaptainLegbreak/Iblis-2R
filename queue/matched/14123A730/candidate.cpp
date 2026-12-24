// Ported by tools/clone_port.py from the verified 0x00000001406E5280 (sub_00000001406E5280): the same code once relocations are masked.
void sub_000000014123A6A0(void* p1, void* p2);   // 0x000000014123A6A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmethod_options_2eproto();   // 0x000000014123A800
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
struct Deletable_14123A780;
extern Deletable_14123A780* g_0000000141D21338;   // 0x0000000141D21338
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSMethodOptions_descriptor_;   // 0x0000000141E78C58

// 0x000000014123A730
void sub_000000014123A730(void* p1, void* p2)
{
    sub_000000014123A6A0(p1, p2);
    void* pValue = (void*)g_0000000141D21338;
    if (!pValue)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmethod_options_2eproto();
        pValue = (void*)g_0000000141D21338;
    }
    void* pKey = (void*)BGSMethodOptions_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}

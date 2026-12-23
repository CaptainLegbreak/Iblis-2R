// Ported by tools/clone_port.py from the verified 0x0000000140754F80 (sub_0000000140754F80): the same code once relocations are masked.
void sub_00000001412BF1F0(void* p1, void* p2);   // 0x00000001412BF1F0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmethod_options_2eproto();   // 0x00000001412BF350
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
struct Deletable_1412BF2D0;
extern Deletable_1412BF2D0* g_0000000141E10560;   // 0x0000000141E10560
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSMethodOptions_descriptor_;   // 0x0000000141F67EC8

// 0x00000001412BF280
void sub_00000001412BF280(void* p1, void* p2)
{
    sub_00000001412BF1F0(p1, p2);
    void* pValue = (void*)g_0000000141E10560;
    if (!pValue)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmethod_options_2eproto();
        pValue = (void*)g_0000000141E10560;
    }
    void* pKey = (void*)BGSMethodOptions_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}

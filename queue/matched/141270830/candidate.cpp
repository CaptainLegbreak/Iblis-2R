// Ported by tools/clone_port.py from the verified 0x0000000140754F80 (sub_0000000140754F80): the same code once relocations are masked.
void sub_00000001412707A0(void* p1, void* p2);   // 0x00000001412707A0
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();   // 0x00000001412708C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
struct Holder;
extern Holder* g_0000000141E10270;   // 0x0000000141E10270
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChannelId_descriptor_;   // 0x0000000141F67850

// 0x0000000141270830
void sub_0000000141270830(void* p1, void* p2)
{
    sub_00000001412707A0(p1, p2);
    void* pValue = (void*)g_0000000141E10270;
    if (!pValue)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();
        pValue = (void*)g_0000000141E10270;
    }
    void* pKey = (void*)ChannelId_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}

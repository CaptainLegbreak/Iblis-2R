// Ported by tools/clone_port.py from the verified 0x00000001406E5280 (sub_00000001406E5280): the same code once relocations are masked.
void sub_00000001411EBE00(void* p1, void* p2);   // 0x00000001411EBE00
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();   // 0x00000001411EBF20
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
struct Holder;
extern Holder* g_0000000141D21048;   // 0x0000000141D21048
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChannelId_descriptor_;   // 0x0000000141E785E0

// 0x00000001411EBE90
void sub_00000001411EBE90(void* p1, void* p2)
{
    sub_00000001411EBE00(p1, p2);
    void* pValue = (void*)g_0000000141D21048;
    if (!pValue)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fchannel_id_2eproto();
        pValue = (void*)g_0000000141D21048;
    }
    void* pKey = (void*)ChannelId_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}

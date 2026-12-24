// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x0000000141221740
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x0000000141221860
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_0000000141221820;
extern Object_0000000141221820* g_0000000141D21268;   // 0x0000000141D21268
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* MessageId_descriptor_;   // 0x0000000141E78A78

// 0x00000001412217D0
void sub_00000001412217D0()
{
    sub_00000001406DFC50();
    if (!((void*)g_0000000141D21268))
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    }
    void* pRecord = (void*)g_0000000141D21268;
    void* pKey = (void*)MessageId_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

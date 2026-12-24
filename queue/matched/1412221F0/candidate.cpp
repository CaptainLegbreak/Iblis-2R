// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x0000000141222160
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();   // 0x0000000141222280
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_0000000141222240;
extern Object_0000000141222240* g_0000000141D21270;   // 0x0000000141D21270
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* VoiceCredentials_descriptor_;   // 0x0000000141E78A90

// 0x00000001412221F0
void sub_00000001412221F0()
{
    sub_00000001406DFC50();
    if (!((void*)g_0000000141D21270))
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fvoice_types_2eproto();
    }
    void* pRecord = (void*)g_0000000141D21270;
    void* pKey = (void*)VoiceCredentials_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

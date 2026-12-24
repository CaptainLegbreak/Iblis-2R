// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x00000001411842E0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();   // 0x0000000141184400
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

extern void* g_0000000141D20C30;   // 0x0000000141D20C30
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SemanticVersion_descriptor_;   // 0x0000000141E77D18

// 0x0000000141184370
void sub_0000000141184370()
{
    sub_00000001406DFC50();
    if (!g_0000000141D20C30)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
    }
    void* pRecord = g_0000000141D20C30;
    void* pKey = (void*)SemanticVersion_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

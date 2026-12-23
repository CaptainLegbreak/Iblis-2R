// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_000000014074F950();   // 0x00000001412ABBA0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2faccount_types_2eproto();   // 0x00000001412ABCC0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

extern void* Identity_default_instance_;   // 0x0000000141E104C0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Identity_descriptor_;   // 0x0000000141F67D68

// 0x00000001412ABC30
void sub_00000001412ABC30()
{
    sub_000000014074F950();
    if (!Identity_default_instance_)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2faccount_types_2eproto();
    }
    void* pRecord = Identity_default_instance_;
    void* pKey = (void*)Identity_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}

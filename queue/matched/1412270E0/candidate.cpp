// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x0000000141227050
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2faccount_types_2eproto();   // 0x0000000141227170
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

extern void* Identity_default_instance_;   // 0x0000000141D21298
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Identity_descriptor_;   // 0x0000000141E78AF8

// 0x00000001412270E0
void sub_00000001412270E0()
{
    sub_00000001406DFC50();
    if (!Identity_default_instance_)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2faccount_types_2eproto();
    }
    void* pRecord = Identity_default_instance_;
    void* pKey = (void*)Identity_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

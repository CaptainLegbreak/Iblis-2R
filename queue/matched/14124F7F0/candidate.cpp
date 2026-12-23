// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_000000014074F950();   // 0x000000014124F760
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_service_2eproto();   // 0x000000014124F880
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

extern void* SendNotificationRequest_default_instance_;   // 0x0000000141E10120
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SendNotificationRequest_descriptor_;   // 0x0000000141F67568

// 0x000000014124F7F0
void sub_000000014124F7F0()
{
    sub_000000014074F950();
    if (!SendNotificationRequest_default_instance_)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_service_2eproto();
    }
    void* pRecord = SendNotificationRequest_default_instance_;
    void* pKey = (void*)SendNotificationRequest_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}

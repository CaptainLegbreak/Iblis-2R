// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x00000001411CADC0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_service_2eproto();   // 0x00000001411CAEE0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

extern void* SendNotificationRequest_default_instance_;   // 0x0000000141D20EF8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SendNotificationRequest_descriptor_;   // 0x0000000141E782F8

// 0x00000001411CAE50
void sub_00000001411CAE50()
{
    sub_00000001406DFC50();
    if (!SendNotificationRequest_default_instance_)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_service_2eproto();
    }
    void* pRecord = SendNotificationRequest_default_instance_;
    void* pKey = (void*)SendNotificationRequest_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

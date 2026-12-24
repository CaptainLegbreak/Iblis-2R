// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x0000000141231B50
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_listener_2eproto();   // 0x0000000141231C70
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_0000000141231C30;
extern Object_0000000141231C30* g_0000000141D212D0;   // 0x0000000141D212D0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* NotificationReceivedNotification_descriptor_;   // 0x0000000141E78B80

// 0x0000000141231BE0
void sub_0000000141231BE0()
{
    sub_00000001406DFC50();
    if (!((void*)g_0000000141D212D0))
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_listener_2eproto();
    }
    void* pRecord = (void*)g_0000000141D212D0;
    void* pKey = (void*)NotificationReceivedNotification_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

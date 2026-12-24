// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x00000001411F5E00
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();   // 0x00000001411F5F20
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Object_00000001411F5EE0;
extern Object_00000001411F5EE0* g_0000000141D210B0;   // 0x0000000141D210B0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameAccountHandle_descriptor_;   // 0x0000000141E786C0

// 0x00000001411F5E90
void sub_00000001411F5E90()
{
    sub_00000001406DFC50();
    if (!((void*)g_0000000141D210B0))
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fgame_account_handle_2eproto();
    }
    void* pRecord = (void*)g_0000000141D210B0;
    void* pKey = (void*)GameAccountHandle_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

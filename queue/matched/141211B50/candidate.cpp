// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_1406A91E0;

void sub_00000001406DFC50();   // 0x0000000141211AC0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();   // 0x0000000141211C20
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct Deletable_14123A780;
extern Deletable_14123A780* g_0000000141D211D0;   // 0x0000000141D211D0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSMessageOptions_descriptor_;   // 0x0000000141E78928

// 0x0000000141211B50
void sub_0000000141211B50()
{
    sub_00000001406DFC50();
    if (!((void*)g_0000000141D211D0))
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();
    }
    void* pRecord = (void*)g_0000000141D211D0;
    void* pKey = (void*)BGSMessageOptions_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, (Owned_1406A91E0*)pRecord);
}

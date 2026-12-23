// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_000000014074F950();   // 0x00000001412A6290
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();   // 0x00000001412A63B0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct Object_00000001412A6370;
extern Object_00000001412A6370* g_0000000141E10490;   // 0x0000000141E10490
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* MessageId_descriptor_;   // 0x0000000141F67CE8

// 0x00000001412A6320
void sub_00000001412A6320()
{
    sub_000000014074F950();
    if (!((void*)g_0000000141E10490))
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fmessage_types_2eproto();
    }
    void* pRecord = (void*)g_0000000141E10490;
    void* pKey = (void*)MessageId_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}

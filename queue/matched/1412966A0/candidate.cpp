// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_000000014074F950();   // 0x0000000141296610
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();   // 0x0000000141296770
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct Deletable_1412BF2D0;
extern Deletable_1412BF2D0* g_0000000141E103F8;   // 0x0000000141E103F8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSMessageOptions_descriptor_;   // 0x0000000141F67B98

// 0x00000001412966A0
void sub_00000001412966A0()
{
    sub_000000014074F950();
    if (!((void*)g_0000000141E103F8))
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fmessage_options_2eproto();
    }
    void* pRecord = (void*)g_0000000141E103F8;
    void* pKey = (void*)BGSMessageOptions_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}

// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_000000014074F950();   // 0x0000000141208B20
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();   // 0x0000000141208C40
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

extern void* g_0000000141E0FE58;   // 0x0000000141E0FE58
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SemanticVersion_descriptor_;   // 0x0000000141F66F88

// 0x0000000141208BB0
void sub_0000000141208BB0()
{
    sub_000000014074F950();
    if (!g_0000000141E0FE58)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();
    }
    void* pRecord = g_0000000141E0FE58;
    void* pKey = (void*)SemanticVersion_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}

void sub_0000000140758010(void* p1, void* p2);   // 0x0000000140758010
void protobuf_AddDesc_common_stat_entry_2eproto();   // 0x0000000140758130
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
extern void* StatEntry_default_instance_;   // 0x0000000141DDCEB0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* StatEntry_descriptor_;   // 0x0000000141EF8608

// 0x00000001407580A0
void sub_00000001407580A0(void* p1, void* p2)
{
    sub_0000000140758010(p1, p2);
    void* pValue = StatEntry_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_common_stat_entry_2eproto();
        pValue = StatEntry_default_instance_;
    }
    void* pKey = (void*)StatEntry_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}

// Ported by tools/clone_port.py from the verified 0x0000000140754F80 (sub_0000000140754F80): the same code once relocations are masked.
void sub_0000000140D6F350(void* p1, void* p2);   // 0x0000000140D6F350
void protobuf_AddDesc_item_identified_2eproto();   // 0x0000000140D6F470
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
struct Object_140D6F430;
extern Object_140D6F430* ItemIdentified_default_instance_;   // 0x0000000141DEB8B0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemIdentified_descriptor_;   // 0x0000000141F64D18

// 0x0000000140D6F3E0
void sub_0000000140D6F3E0(void* p1, void* p2)
{
    sub_0000000140D6F350(p1, p2);
    void* pValue = (void*)ItemIdentified_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_item_identified_2eproto();
        pValue = (void*)ItemIdentified_default_instance_;
    }
    void* pKey = (void*)ItemIdentified_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}

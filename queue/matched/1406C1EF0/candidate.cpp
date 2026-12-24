void sub_00000001406C1E60(void* p1, void* p2);   // 0x00000001406C1E60
void protobuf_AddDesc_item_chronicle_added_2eproto();   // 0x00000001406C1F80
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct sub_00000001406C1F40_Object;
extern sub_00000001406C1F40_Object* ItemChronicleAdded_default_instance_;   // 0x0000000141CEDBB8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemChronicleAdded_descriptor_;   // 0x0000000141E09100

// 0x00000001406C1EF0
void sub_00000001406C1EF0(void* p1, void* p2)
{
    sub_00000001406C1E60(p1, p2);
    sub_00000001406C1F40_Object* pType = ItemChronicleAdded_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_chronicle_added_2eproto();
        pType = ItemChronicleAdded_default_instance_;
    }
    void* pKey = (void*)ItemChronicleAdded_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}

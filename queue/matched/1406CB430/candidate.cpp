void sub_00000001406CB3A0(void* p1, void* p2);   // 0x00000001406CB3A0
void protobuf_AddDesc_item_repaired_2eproto();   // 0x00000001406CB4C0
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct sub_00000001406CB480_Object;
extern sub_00000001406CB480_Object* ItemRepaired_default_instance_;   // 0x0000000141CEDBE8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemRepaired_descriptor_;   // 0x0000000141E09190

// 0x00000001406CB430
void sub_00000001406CB430(void* p1, void* p2)
{
    sub_00000001406CB3A0(p1, p2);
    sub_00000001406CB480_Object* pType = ItemRepaired_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_item_repaired_2eproto();
        pType = ItemRepaired_default_instance_;
    }
    void* pKey = (void*)ItemRepaired_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}

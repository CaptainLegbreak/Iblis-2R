void sub_00000001406C3150(void* p1, void* p2);   // 0x00000001406C3150
void protobuf_AddDesc_common_item_detailed_state_2eproto();   // 0x00000001406C3270
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

struct sub_00000001406C3230_Object;
extern sub_00000001406C3230_Object* ItemDetails_default_instance_;   // 0x0000000141CEDBC0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ItemDetails_descriptor_;   // 0x0000000141E09120

// 0x00000001406C31E0
void sub_00000001406C31E0(void* p1, void* p2)
{
    sub_00000001406C3150(p1, p2);
    sub_00000001406C3230_Object* pType = ItemDetails_default_instance_;
    if (!pType)
    {
        protobuf_AddDesc_common_item_detailed_state_2eproto();
        pType = ItemDetails_default_instance_;
    }
    void* pKey = (void*)ItemDetails_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pKey, reinterpret_cast<Owned_1406A91E0*>(pType));
}

// Ported by tools/clone_port.py from the verified 0x0000000140754F80 (sub_0000000140754F80): the same code once relocations are masked.
void sub_0000000140D6C410(void* p1, void* p2);   // 0x0000000140D6C410
void protobuf_AddDesc_frontend_character_created_2eproto();   // 0x0000000140D6C530
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pManager, void* pKey, Owned_140718EE0* pValue);   // 0x0000000140A6A0B0
struct sub_0000000140D6C4F0_Object;
extern sub_0000000140D6C4F0_Object* CharacterCreated_default_instance_;   // 0x0000000141DEB898
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* CharacterCreated_descriptor_;   // 0x0000000141F64CD0

// 0x0000000140D6C4A0
void sub_0000000140D6C4A0(void* p1, void* p2)
{
    sub_0000000140D6C410(p1, p2);
    void* pValue = (void*)CharacterCreated_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_frontend_character_created_2eproto();
        pValue = (void*)CharacterCreated_default_instance_;
    }
    void* pKey = (void*)CharacterCreated_descriptor_;
    void* pManager = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pManager, pKey, (Owned_140718EE0*)pValue);
}

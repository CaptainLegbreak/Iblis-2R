// 0x00000001406E94F0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406E9570
{
    virtual ~Deletable_00000001406E9570();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406E9570* Skill_default_instance_;   // 0x0000000141CEDCB0
extern Deletable_00000001406E9570* g_0000000141CEDCA8;   // 0x0000000141CEDCA8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Skill_descriptor_;   // 0x0000000141E093D8
extern const ::google::protobuf::Descriptor* SkillState_descriptor_;   // 0x0000000141E093D0

void sub_00000001406E9460(void* p1, void* p2);   // 0x00000001406E9460
void protobuf_AddDesc_common_skill_state_2eproto();   // 0x00000001406E95E0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406E94F0
void* sub_00000001406E94F0(void* p1, void* p2)
{
    sub_00000001406E9460(p1, p2);
    Deletable_00000001406E9570* pFirst = Skill_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_common_skill_state_2eproto();
        pFirst = Skill_default_instance_;
    }
    void* pFirstName = (void*)Skill_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406E9570* pSecond = g_0000000141CEDCA8;
    if (!pSecond)
    {
        protobuf_AddDesc_common_skill_state_2eproto();
        pSecond = g_0000000141CEDCA8;
    }
    void* pSecondName = (void*)SkillState_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}

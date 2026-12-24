// 0x0000000140CED200  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140CED280
{
    virtual ~Deletable_0000000140CED280();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000140CED280* SkillPointUsed_default_instance_;   // 0x0000000141CFC698
extern void* SkillPointUsed_SkillUpdateDetails_default_instance_;   // 0x0000000141CFC690
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* SkillPointUsed_descriptor_;   // 0x0000000141E75AE8
extern const ::google::protobuf::Descriptor* SkillPointUsed_SkillUpdateDetails_descriptor_;   // 0x0000000141E75AD0

void sub_0000000140CED170(void* p1, void* p2);   // 0x0000000140CED170
void protobuf_AddDesc_game_skill_point_used_2eproto();   // 0x0000000140CED2F0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CED200
void* sub_0000000140CED200(void* p1, void* p2)
{
    sub_0000000140CED170(p1, p2);
    Deletable_0000000140CED280* pFirst = SkillPointUsed_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_skill_point_used_2eproto();
        pFirst = SkillPointUsed_default_instance_;
    }
    void* pFirstName = (void*)SkillPointUsed_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000140CED280* pSecond = (Deletable_0000000140CED280*)SkillPointUsed_SkillUpdateDetails_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_game_skill_point_used_2eproto();
        pSecond = (Deletable_0000000140CED280*)SkillPointUsed_SkillUpdateDetails_default_instance_;
    }
    void* pSecondName = (void*)SkillPointUsed_SkillUpdateDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}

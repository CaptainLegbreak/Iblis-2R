// 0x00000001407591F0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140759270
{
    virtual ~Deletable_0000000140759270();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140759270* Skill_default_instance_;   // 0x0000000141DDCEB8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140759270* g_0000000141DDCEC0;   // 0x0000000141DDCEC0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Skill_descriptor_;   // 0x0000000141EF8640
extern void* SkillState_descriptor_;   // 0x0000000141EF8638

void sub_0000000140759160(void* p1, void* p2);   // 0x0000000140759160
void protobuf_AddDesc_common_skill_state_2eproto();   // 0x00000001407592E0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001407591F0
void* sub_00000001407591F0(void* p1, void* p2)
{
    sub_0000000140759160(p1, p2);
    Deletable_0000000140759270* pFirst = Skill_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_common_skill_state_2eproto();
        pFirst = Skill_default_instance_;
    }
    void* pFirstName = Skill_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140759270* pSecond = g_0000000141DDCEC0;
    if (!pSecond)
    {
        protobuf_AddDesc_common_skill_state_2eproto();
        pSecond = g_0000000141DDCEC0;
    }
    void* pSecondName = SkillState_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

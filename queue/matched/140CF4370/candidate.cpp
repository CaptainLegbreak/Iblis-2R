// 0x0000000140CF4370  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140CF43F0
{
    virtual ~Deletable_0000000140CF43F0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_0000000140CF43F0* QuestRewardUpdate_default_instance_;   // 0x0000000141CFC6C0
extern Deletable_0000000140CF43F0* g_0000000141CFC6B8;   // 0x0000000141CFC6B8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* QuestRewardUpdate_descriptor_;   // 0x0000000141E75B50
extern const ::google::protobuf::Descriptor* QuestRewardUpdate_QuestRewardDetails_descriptor_;   // 0x0000000141E75B40

void sub_0000000140CF42E0(void* p1, void* p2);   // 0x0000000140CF42E0
void protobuf_AddDesc_game_quest_reward_update_2eproto();   // 0x0000000140CF4460
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x0000000140CF4370
void* sub_0000000140CF4370(void* p1, void* p2)
{
    sub_0000000140CF42E0(p1, p2);
    Deletable_0000000140CF43F0* pFirst = QuestRewardUpdate_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_quest_reward_update_2eproto();
        pFirst = QuestRewardUpdate_default_instance_;
    }
    void* pFirstName = (void*)QuestRewardUpdate_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_0000000140CF43F0* pSecond = g_0000000141CFC6B8;
    if (!pSecond)
    {
        protobuf_AddDesc_game_quest_reward_update_2eproto();
        pSecond = g_0000000141CFC6B8;
    }
    void* pSecondName = (void*)QuestRewardUpdate_QuestRewardDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}

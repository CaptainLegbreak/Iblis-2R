// 0x0000000140D78640  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140D786C0
{
    virtual ~Deletable_0000000140D786C0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140D786C0* QuestRewardUpdate_default_instance_;   // 0x0000000141DEB8F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140D786C0* g_0000000141DEB8E8;   // 0x0000000141DEB8E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* QuestRewardUpdate_descriptor_;   // 0x0000000141F64DC0
extern void* QuestRewardUpdate_QuestRewardDetails_descriptor_;   // 0x0000000141F64DB0

void sub_0000000140D785B0(void* p1, void* p2);   // 0x0000000140D785B0
void protobuf_AddDesc_game_quest_reward_update_2eproto();   // 0x0000000140D78730
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D78640
void* sub_0000000140D78640(void* p1, void* p2)
{
    sub_0000000140D785B0(p1, p2);
    Deletable_0000000140D786C0* pFirst = QuestRewardUpdate_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_quest_reward_update_2eproto();
        pFirst = QuestRewardUpdate_default_instance_;
    }
    void* pFirstName = QuestRewardUpdate_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140D786C0* pSecond = g_0000000141DEB8E8;
    if (!pSecond)
    {
        protobuf_AddDesc_game_quest_reward_update_2eproto();
        pSecond = g_0000000141DEB8E8;
    }
    void* pSecondName = QuestRewardUpdate_QuestRewardDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

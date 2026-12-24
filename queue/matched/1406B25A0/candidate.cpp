// 0x00000001406B25A0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406B2620
{
    virtual ~Deletable_00000001406B2620();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406B2620* QuestUpdate_default_instance_;   // 0x0000000141CEDB60
extern Deletable_00000001406B2620* g_0000000141CEDB58;   // 0x0000000141CEDB58
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* QuestUpdate_descriptor_;   // 0x0000000141E09010
extern const ::google::protobuf::Descriptor* QuestUpdate_QuestProgressDetails_descriptor_;   // 0x0000000141E09028

void sub_00000001406B2510(void* p1, void* p2);   // 0x00000001406B2510
void protobuf_AddDesc_game_quest_update_2eproto();   // 0x00000001406B2690
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406B25A0
void* sub_00000001406B25A0(void* p1, void* p2)
{
    sub_00000001406B2510(p1, p2);
    Deletable_00000001406B2620* pFirst = QuestUpdate_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_quest_update_2eproto();
        pFirst = QuestUpdate_default_instance_;
    }
    void* pFirstName = (void*)QuestUpdate_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406B2620* pSecond = g_0000000141CEDB58;
    if (!pSecond)
    {
        protobuf_AddDesc_game_quest_update_2eproto();
        pSecond = g_0000000141CEDB58;
    }
    void* pSecondName = (void*)QuestUpdate_QuestProgressDetails_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}

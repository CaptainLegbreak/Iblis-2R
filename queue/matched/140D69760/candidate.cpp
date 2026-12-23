// 0x0000000140D69760  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140D697E0
{
    virtual ~Deletable_0000000140D697E0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140D697E0* PlayerActivityChanged_default_instance_;   // 0x0000000141DEB888
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140D697E0* g_0000000141DEB880;   // 0x0000000141DEB880
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* PlayerActivityChanged_descriptor_;   // 0x0000000141F64C90
extern void* PlayerActivityChanged_SegmentDetails_descriptor_;   // 0x0000000141F64C88

void sub_0000000140D696D0(void* p1, void* p2);   // 0x0000000140D696D0
void protobuf_AddDesc_game_player_activity_changed_2eproto();   // 0x0000000140D69850
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D69760
void* sub_0000000140D69760(void* p1, void* p2)
{
    sub_0000000140D696D0(p1, p2);
    Deletable_0000000140D697E0* pFirst = PlayerActivityChanged_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_player_activity_changed_2eproto();
        pFirst = PlayerActivityChanged_default_instance_;
    }
    void* pFirstName = PlayerActivityChanged_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140D697E0* pSecond = g_0000000141DEB880;
    if (!pSecond)
    {
        protobuf_AddDesc_game_player_activity_changed_2eproto();
        pSecond = g_0000000141DEB880;
    }
    void* pSecondName = PlayerActivityChanged_SegmentDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

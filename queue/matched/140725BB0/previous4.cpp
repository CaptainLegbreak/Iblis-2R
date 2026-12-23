// 0x0000000140725BB0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140725C30
{
    virtual ~Deletable_0000000140725C30();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140725C30* ActUpdated_default_instance_;   // 0x0000000141DDCD80
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140725C30* g_0000000141DDCD78;   // 0x0000000141DDCD78
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ActUpdated_descriptor_;   // 0x0000000141EF8298
extern void* ActUpdated_ActSessionDetails_descriptor_;   // 0x0000000141EF82A8

void sub_0000000140725B20(void* p1, void* p2);   // 0x0000000140725B20
void protobuf_AddDesc_game_act_updated_2eproto();   // 0x0000000140725CA0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140725BB0
void* sub_0000000140725BB0(void* p1, void* p2)
{
    sub_0000000140725B20(p1, p2);
    Deletable_0000000140725C30* pFirst = ActUpdated_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_act_updated_2eproto();
        pFirst = ActUpdated_default_instance_;
    }
    void* pFirstName = ActUpdated_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140725C30* pSecond = g_0000000141DDCD78;
    if (!pSecond)
    {
        protobuf_AddDesc_game_act_updated_2eproto();
        pSecond = g_0000000141DDCD78;
    }
    void* pSecondName = ActUpdated_ActSessionDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

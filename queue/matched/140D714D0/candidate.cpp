// 0x0000000140D714D0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141DEB8C0;   // 0x0000000141DEB8C0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141DEB8C8;   // 0x0000000141DEB8C8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* SkillPointUsed_descriptor_;   // 0x0000000141F64D58
extern void* SkillPointUsed_SkillUpdateDetails_descriptor_;   // 0x0000000141F64D40

void sub_0000000140D71440(void* p1, void* p2);   // 0x0000000140D71440
void protobuf_AddDesc_game_skill_point_used_2eproto();   // 0x0000000140D715C0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D714D0
void* sub_0000000140D714D0(void* p1, void* p2)
{
    sub_0000000140D71440(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141DEB8C0;
    if (!pFirst)
    {
        protobuf_AddDesc_game_skill_point_used_2eproto();
        pFirst = g_0000000141DEB8C0;
    }
    void* pFirstName = SkillPointUsed_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141DEB8C8;
    if (!pSecond)
    {
        protobuf_AddDesc_game_skill_point_used_2eproto();
        pSecond = g_0000000141DEB8C8;
    }
    void* pSecondName = SkillPointUsed_SkillUpdateDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

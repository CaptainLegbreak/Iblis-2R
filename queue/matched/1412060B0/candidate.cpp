// 0x00000001412060B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000141206130
{
    virtual ~Deletable_0000000141206130();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000141206130* Score_default_instance_;   // 0x0000000141E0FE48
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141206130* Rank_default_instance_;   // 0x0000000141E0FE50
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Score_descriptor_;   // 0x0000000141F66F68
extern void* Rank_descriptor_;   // 0x0000000141F66F50

void sub_0000000141206020(void* p1, void* p2);   // 0x0000000141206020
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_types_2eproto();   // 0x00000001412061A0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412060B0
void* sub_00000001412060B0(void* p1, void* p2)
{
    sub_0000000141206020(p1, p2);
    Deletable_0000000141206130* pFirst = Score_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_types_2eproto();
        pFirst = Score_default_instance_;
    }
    void* pFirstName = Score_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000141206130* pSecond = Rank_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fleaderboard_types_2eproto();
        pSecond = Rank_default_instance_;
    }
    void* pSecondName = Rank_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

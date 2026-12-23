// 0x0000000140D676B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140D67730
{
    virtual ~Deletable_0000000140D67730();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140D67730* CompletedRespec_default_instance_;   // 0x0000000141DEB878
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140D67730* CompletedRespec_RespecDetails_default_instance_;   // 0x0000000141DEB870
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* CompletedRespec_descriptor_;   // 0x0000000141F64C78
extern void* CompletedRespec_RespecDetails_descriptor_;   // 0x0000000141F64C68

void sub_0000000140D67620(void* p1, void* p2);   // 0x0000000140D67620
void protobuf_AddDesc_game_completed_respec_2eproto();   // 0x0000000140D677A0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140D676B0
void* sub_0000000140D676B0(void* p1, void* p2)
{
    sub_0000000140D67620(p1, p2);
    Deletable_0000000140D67730* pFirst = CompletedRespec_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_game_completed_respec_2eproto();
        pFirst = CompletedRespec_default_instance_;
    }
    void* pFirstName = CompletedRespec_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140D67730* pSecond = CompletedRespec_RespecDetails_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_game_completed_respec_2eproto();
        pSecond = CompletedRespec_RespecDetails_default_instance_;
    }
    void* pSecondName = CompletedRespec_RespecDetails_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

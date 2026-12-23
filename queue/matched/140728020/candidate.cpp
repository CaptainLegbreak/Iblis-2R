struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

struct Owned_140728070
{
    virtual ~Owned_140728070();
};

extern Owned_140728070* GameStarted_default_instance_;   // 0x0000000141DDCD88
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameStarted_descriptor_;   // 0x0000000141EF82D0

void sub_0000000140727F90(void* p1, void* p2);   // 0x0000000140727F90
void protobuf_AddDesc_game_started_2eproto();   // 0x00000001407280B0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140728020
void* sub_0000000140728020(void* p1, void* p2)
{
    sub_0000000140727F90(p1, p2);
    Owned_140728070* pDescriptor = GameStarted_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_game_started_2eproto();
        pDescriptor = GameStarted_default_instance_;
    }
    void* pName = (void*)GameStarted_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pDescriptor);
}

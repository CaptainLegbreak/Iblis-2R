struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

struct Owned_1406B8370
{
    virtual ~Owned_1406B8370();
};

extern Owned_1406B8370* GameStarted_default_instance_;   // 0x0000000141CEDB78
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameStarted_descriptor_;   // 0x0000000141E09068

void sub_00000001406B8290(void* p1, void* p2);   // 0x00000001406B8290
void protobuf_AddDesc_game_started_2eproto();   // 0x00000001406B83B0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406B8320
void* sub_00000001406B8320(void* p1, void* p2)
{
    sub_00000001406B8290(p1, p2);
    Owned_1406B8370* pDescriptor = GameStarted_default_instance_;
    if (!pDescriptor)
    {
        protobuf_AddDesc_game_started_2eproto();
        pDescriptor = GameStarted_default_instance_;
    }
    void* pName = (void*)GameStarted_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pName, (Owned_1406A91E0*)pDescriptor);
}

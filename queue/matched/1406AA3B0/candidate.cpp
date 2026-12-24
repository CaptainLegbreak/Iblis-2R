// 0x00000001406AA3B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406AA430
{
    virtual ~Deletable_00000001406AA430();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406AA430* GameClientOpened_default_instance_;   // 0x0000000141CEDB20
extern Deletable_00000001406AA430* g_0000000141CEDB28;   // 0x0000000141CEDB28
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameClientOpened_descriptor_;   // 0x0000000141E08F90
extern const ::google::protobuf::Descriptor* GameClientOpened_OpeningContext_descriptor_;   // 0x0000000141E08F80

void sub_00000001406AA320(void* p1, void* p2);   // 0x00000001406AA320
void protobuf_AddDesc_client_game_opened_2eproto();   // 0x00000001406AA4A0
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406AA3B0
void* sub_00000001406AA3B0(void* p1, void* p2)
{
    sub_00000001406AA320(p1, p2);
    Deletable_00000001406AA430* pFirst = GameClientOpened_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_game_opened_2eproto();
        pFirst = GameClientOpened_default_instance_;
    }
    void* pFirstName = (void*)GameClientOpened_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406AA430* pSecond = g_0000000141CEDB28;
    if (!pSecond)
    {
        protobuf_AddDesc_client_game_opened_2eproto();
        pSecond = g_0000000141CEDB28;
    }
    void* pSecondName = (void*)GameClientOpened_OpeningContext_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}

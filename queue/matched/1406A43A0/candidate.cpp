// 0x00000001406A43A0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406A4420* GameClientClosed_default_instance_;   // 0x0000000141CEDB08
extern Deletable_00000001406A4420* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141CEDB10
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameClientClosed_descriptor_;   // 0x0000000141E08F50
extern const ::google::protobuf::Descriptor* GameClientClosed_ClosingContext_descriptor_;   // 0x0000000141E08F48

void sub_00000001406A4310(void* p1, void* p2);   // 0x00000001406A4310
void protobuf_AddDesc_client_game_closed_2eproto();   // 0x00000001406A4490
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406A43A0
void* sub_00000001406A43A0(void* p1, void* p2)
{
    sub_00000001406A4310(p1, p2);
    Deletable_00000001406A4420* pFirst = GameClientClosed_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_game_closed_2eproto();
        pFirst = GameClientClosed_default_instance_;
    }
    void* pFirstName = (void*)GameClientClosed_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406A4420* pSecond = GameClientClosed_ClosingContext_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_client_game_closed_2eproto();
        pSecond = GameClientClosed_ClosingContext_default_instance_;
    }
    void* pSecondName = (void*)GameClientClosed_ClosingContext_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}

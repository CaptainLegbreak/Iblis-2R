// 0x00000001407140A0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* GameClientClosed_default_instance_;   // 0x0000000141DDCD18
extern Deletable_0000000140714120* GameClientClosed_ClosingContext_default_instance_;   // 0x0000000141DDCD20
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* GameClientClosed_descriptor_;   // 0x0000000141EF81B8
extern const ::google::protobuf::Descriptor* GameClientClosed_ClosingContext_descriptor_;   // 0x0000000141EF81B0

void sub_0000000140714010(void* p1, void* p2);   // 0x0000000140714010
void protobuf_AddDesc_client_game_closed_2eproto();   // 0x0000000140714190
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001407140A0
void* sub_00000001407140A0(void* p1, void* p2)
{
    sub_0000000140714010(p1, p2);
    Deletable_0000000140714120* pFirst = GameClientClosed_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_game_closed_2eproto();
        pFirst = GameClientClosed_default_instance_;
    }
    void* pFirstName = (void*)GameClientClosed_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = GameClientClosed_ClosingContext_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_client_game_closed_2eproto();
        pSecond = GameClientClosed_ClosingContext_default_instance_;
    }
    void* pSecondName = (void*)GameClientClosed_ClosingContext_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

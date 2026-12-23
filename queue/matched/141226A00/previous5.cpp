// 0x0000000141226A00  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000141226A80
{
    virtual ~Deletable_0000000141226A80();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000141226A80* g_0000000141E0FFB0;   // 0x0000000141E0FFB0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141226A80* TitleIconContentHandle_default_instance_;   // 0x0000000141E0FFA8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* ContentHandle_descriptor_;   // 0x0000000141F67250
extern void* TitleIconContentHandle_descriptor_;   // 0x0000000141F67240

void sub_0000000141226970(void* p1, void* p2);   // 0x0000000141226970
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();   // 0x0000000141226AF0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141226A00
void* sub_0000000141226A00(void* p1, void* p2)
{
    sub_0000000141226970(p1, p2);
    Deletable_0000000141226A80* pFirst = g_0000000141E0FFB0;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();
        pFirst = g_0000000141E0FFB0;
    }
    void* pFirstName = ContentHandle_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000141226A80* pSecond = TitleIconContentHandle_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fcontent_handle_types_2eproto();
        pSecond = TitleIconContentHandle_default_instance_;
    }
    void* pSecondName = TitleIconContentHandle_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

// 0x0000000140744F20  registers two generated messages' default instances by name, building them on first use.

struct Deletable_0000000140744FA0
{
    virtual ~Deletable_0000000140744FA0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140744FA0* ChangedInputMethod_default_instance_;   // 0x0000000141DDCE38
extern Deletable_0000000140744FA0* g_0000000141DDCE40;   // 0x0000000141DDCE40
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChangedInputMethod_descriptor_;   // 0x0000000141EF84C0
extern const ::google::protobuf::Descriptor* ChangedInputMethod_InputMethodUsage_descriptor_;   // 0x0000000141EF84C8

void sub_0000000140744E90(void* p1, void* p2);   // 0x0000000140744E90
void protobuf_AddDesc_client_changed_input_method_2eproto();   // 0x0000000140745010
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140744F20
void* sub_0000000140744F20(void* p1, void* p2)
{
    sub_0000000140744E90(p1, p2);
    Deletable_0000000140744FA0* pFirst = ChangedInputMethod_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_changed_input_method_2eproto();
        pFirst = ChangedInputMethod_default_instance_;
    }
    void* pFirstName = (void*)ChangedInputMethod_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140744FA0* pSecond = g_0000000141DDCE40;
    if (!pSecond)
    {
        protobuf_AddDesc_client_changed_input_method_2eproto();
        pSecond = g_0000000141DDCE40;
    }
    void* pSecondName = (void*)ChangedInputMethod_InputMethodUsage_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}

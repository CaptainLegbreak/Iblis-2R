// 0x00000001406D5220  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406D52A0
{
    virtual ~Deletable_00000001406D52A0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406D52A0* ChangedInputMethod_default_instance_;   // 0x0000000141CEDC28
extern Deletable_00000001406D52A0* g_0000000141CEDC30;   // 0x0000000141CEDC30
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* ChangedInputMethod_descriptor_;   // 0x0000000141E09258
extern const ::google::protobuf::Descriptor* ChangedInputMethod_InputMethodUsage_descriptor_;   // 0x0000000141E09260

void sub_00000001406D5190(void* p1, void* p2);   // 0x00000001406D5190
void protobuf_AddDesc_client_changed_input_method_2eproto();   // 0x00000001406D5310
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406D5220
void* sub_00000001406D5220(void* p1, void* p2)
{
    sub_00000001406D5190(p1, p2);
    Deletable_00000001406D52A0* pFirst = ChangedInputMethod_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_changed_input_method_2eproto();
        pFirst = ChangedInputMethod_default_instance_;
    }
    void* pFirstName = (void*)ChangedInputMethod_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406D52A0* pSecond = g_0000000141CEDC30;
    if (!pSecond)
    {
        protobuf_AddDesc_client_changed_input_method_2eproto();
        pSecond = g_0000000141CEDC30;
    }
    void* pSecondName = (void*)ChangedInputMethod_InputMethodUsage_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}

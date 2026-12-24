// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_000000014117E290
{
    virtual ~Deletable_000000014117E290();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_000000014117E290* Whisper_default_instance_;   // 0x0000000141D20C18
extern Deletable_000000014117E290* WhisperView_default_instance_;   // 0x0000000141D20C10
extern Deletable_000000014117E290* SendOptions_default_instance_;   // 0x0000000141D20C08
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Whisper_descriptor_;   // 0x0000000141E77CA8
extern const ::google::protobuf::Descriptor* WhisperView_descriptor_;   // 0x0000000141E77CD0
extern const ::google::protobuf::Descriptor* SendOptions_descriptor_;   // 0x0000000141E77CB0

void sub_000000014117E150(void* p1, void* p2);   // 0x000000014117E150
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();   // 0x000000014117E330
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x000000014117E1E0
void* sub_000000014117E1E0(void* p1, void* p2)
{
    sub_000000014117E150(p1, p2);
    Deletable_000000014117E290* pFirst = Whisper_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        pFirst = Whisper_default_instance_;
    }
    void* pFirstName = (void*)Whisper_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_000000014117E290* pSecond = WhisperView_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        pSecond = WhisperView_default_instance_;
    }
    void* pSecondName = (void*)WhisperView_descriptor_;
    pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
    Deletable_000000014117E290* pThird = SendOptions_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        pThird = SendOptions_default_instance_;
    }
    void* pThirdName = (void*)SendOptions_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pThirdName, reinterpret_cast<Owned_1406A91E0*>(pThird));
}

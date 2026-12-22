// Registers three generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E0FE40;   // 0x0000000141E0FE40
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE38;   // 0x0000000141E0FE38
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E0FE30;   // 0x0000000141E0FE30
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Whisper_descriptor_;   // 0x0000000141F66F18
extern void* WhisperView_descriptor_;   // 0x0000000141F66F40
extern void* SendOptions_descriptor_;   // 0x0000000141F66F20

void sub_0000000141202990(void* p1, void* p2);   // 0x0000000141202990
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();   // 0x0000000141202B70
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141202A20
void* sub_0000000141202A20(void* p1, void* p2)
{
    sub_0000000141202990(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E0FE40;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        pFirst = g_0000000141E0FE40;
    }
    void* pFirstName = Whisper_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E0FE38;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        pSecond = g_0000000141E0FE38;
    }
    void* pSecondName = WhisperView_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E0FE30;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_types_2eproto();
        pThird = g_0000000141E0FE30;
    }
    void* pThirdName = SendOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
}

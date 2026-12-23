// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_0000000141252C90
{
    virtual ~Deletable_0000000141252C90();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000141252C90* Target_default_instance_;   // 0x0000000141E10158
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141252C90* TargetIdentity_default_instance_;   // 0x0000000141E10150
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141252C90* Subscription_default_instance_;   // 0x0000000141E10140
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000141252C90* Notification_default_instance_;   // 0x0000000141E10148
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Target_descriptor_;   // 0x0000000141F675E0
extern void* TargetIdentity_descriptor_;   // 0x0000000141F675B8
extern void* Subscription_descriptor_;   // 0x0000000141F675D8
extern void* Notification_descriptor_;   // 0x0000000141F675F8

void sub_0000000141252B10(void* p1, void* p2);   // 0x0000000141252B10
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();   // 0x0000000141252D50
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141252BA0
void* sub_0000000141252BA0(void* p1, void* p2)
{
    sub_0000000141252B10(p1, p2);
    Deletable_0000000141252C90* pFirst = Target_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pFirst = Target_default_instance_;
    }
    void* pFirstName = Target_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000141252C90* pSecond = TargetIdentity_default_instance_;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pSecond = TargetIdentity_default_instance_;
    }
    void* pSecondName = TargetIdentity_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000141252C90* pThird = Subscription_default_instance_;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pThird = Subscription_default_instance_;
    }
    void* pThirdName = Subscription_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
    Deletable_0000000141252C90* pFourth = Notification_default_instance_;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fnotification_types_2eproto();
        pFourth = Notification_default_instance_;
    }
    void* pFourthName = Notification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pFourthName, reinterpret_cast<Owned_140718EE0*>(pFourth));
}

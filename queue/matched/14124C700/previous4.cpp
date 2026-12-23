// Registers four generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E10100;   // 0x0000000141E10100
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10110;   // 0x0000000141E10110
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10108;   // 0x0000000141E10108
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* Notification_default_instance_;   // 0x0000000141E10118
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* UserDescription_descriptor_;   // 0x0000000141F67538
extern void* Filter_descriptor_;   // 0x0000000141F67550
extern void* SendNotificationOptions_descriptor_;   // 0x0000000141F67530
extern void* Notification_descriptor_;   // 0x0000000141F67560

void sub_000000014124C670(void* p1, void* p2);   // 0x000000014124C670
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();   // 0x000000014124C8F0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014124C700
void* sub_000000014124C700(void* p1, void* p2)
{
    sub_000000014124C670(p1, p2);
    Deletable_0000000140714120* pFirst = g_0000000141E10100;
    if (!pFirst)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pFirst = g_0000000141E10100;
    }
    void* pFirstName = UserDescription_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_0000000140714120* pSecond = g_0000000141E10110;
    if (!pSecond)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pSecond = g_0000000141E10110;
    }
    void* pSecondName = Filter_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
    Deletable_0000000140714120* pThird = g_0000000141E10108;
    if (!pThird)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pThird = g_0000000141E10108;
    }
    void* pThirdName = SendNotificationOptions_descriptor_;
    pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pThirdName, reinterpret_cast<Owned_140718EE0*>(pThird));
    Deletable_0000000140714120* pFourth = Notification_default_instance_;
    if (!pFourth)
    {
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv2_2fnotification_types_2eproto();
        pFourth = Notification_default_instance_;
    }
    void* pFourthName = Notification_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pFourthName, reinterpret_cast<Owned_140718EE0*>(pFourth));
}

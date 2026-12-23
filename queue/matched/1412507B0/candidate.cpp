// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001412507B0
{
    virtual ~Deletable_00000001412507B0();
};

extern Deletable_00000001412507B0* SubscribeRequest_default_instance_;   // 0x0000000141E10138
extern Deletable_00000001412507B0* SubscribeRequest_reflection_;   // 0x0000000141F675B0
extern Deletable_00000001412507B0* UnsubscribeRequest_default_instance_;   // 0x0000000141E10128
extern Deletable_00000001412507B0* UnsubscribeRequest_reflection_;   // 0x0000000141F675A0
extern Deletable_00000001412507B0* PublishRequest_default_instance_;   // 0x0000000141E10130
extern Deletable_00000001412507B0* PublishRequest_reflection_;   // 0x0000000141F67588

// 0x00000001412507B0
void sub_00000001412507B0()
{
    delete SubscribeRequest_default_instance_;
    delete SubscribeRequest_reflection_;
    delete UnsubscribeRequest_default_instance_;
    delete UnsubscribeRequest_reflection_;
    delete PublishRequest_default_instance_;
    delete PublishRequest_reflection_;
}

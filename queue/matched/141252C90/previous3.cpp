// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141252C90
{
    virtual ~Deletable_0000000141252C90();
};

extern Deletable_0000000141252C90* Target_default_instance_;   // 0x0000000141E10158
extern Deletable_0000000141252C90* Target_reflection_;   // 0x0000000141F675E8
extern Deletable_0000000141252C90* TargetIdentity_default_instance_;   // 0x0000000141E10150
extern Deletable_0000000141252C90* TargetIdentity_reflection_;   // 0x0000000141F675C0
extern Deletable_0000000141252C90* Subscription_default_instance_;   // 0x0000000141E10140
extern Deletable_0000000141252C90* Subscription_reflection_;   // 0x0000000141F675C8
extern Deletable_0000000141252C90* Notification_default_instance_;   // 0x0000000141E10148
extern Deletable_0000000141252C90* Notification_reflection_;   // 0x0000000141F675F0

// 0x0000000141252C90
void sub_0000000141252C90()
{
    delete Target_default_instance_;
    delete Target_reflection_;
    delete TargetIdentity_default_instance_;
    delete TargetIdentity_reflection_;
    delete Subscription_default_instance_;
    delete Subscription_reflection_;
    delete Notification_default_instance_;
    delete Notification_reflection_;
}
